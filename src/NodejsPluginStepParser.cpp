// MIT License
//
// Copyright (C) 2022-2026 Geraldo Luis da Silva Ribeiro
//
// ░░░░░░░░░░░░░░░░░
// ░░░░░░░█▀▀░▀█▀░░░
// ░░░█░█░█░░░░█░░░░
// ░░░█▀▀░▀▀▀░▀▀▀░░░
// ░░░▀░░░░░░░░░░░░░
// ░░░░░░░░░░░░░░░░░
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to
// deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
// IN THE SOFTWARE.

#include "NodejsPluginStepParser.hpp"

#include <algorithm>

namespace microci {

void NodejsPluginStepParser::Parse(const YAML::Node &step) {
  auto cmdsStr = std::string{};
  auto cmds    = std::vector<std::string>{};
  auto line    = std::string{};
  auto data    = mMicroCI->DefaultDataTemplate();
  auto volumes = parseVolumes(step);
  auto envs    = parseEnvs(step);

  // Keep npm caches writable when the default non-root user is used. NODE_PATH
  // also makes the packages bundled by the microci_nodejs image discoverable.
  auto hasEnv = [&envs](const std::string &name) {
    return std::any_of(envs.cbegin(), envs.cend(),
                       [&name](const EnvironmentVariable &env) { return env.name == name; });
  };
  if (!hasEnv("HOME")) {
    envs.insert(EnvironmentVariable{"HOME", "/tmp"});
  }
  if (!hasEnv("npm_config_cache")) {
    envs.insert(EnvironmentVariable{"npm_config_cache", "/tmp/.npm"});
  }
  if (!hasEnv("NODE_PATH")) {
    envs.insert(EnvironmentVariable{"NODE_PATH", "/usr/local/lib/node_modules"});
  }

  data                     = parseRunAs(step, data, "user");
  data                     = parseNetwork(step, data, "none");
  data                     = parseDevices(step, data);
  tie(data, volumes, envs) = parseSsh(step, data, volumes, envs);

  if (step["plugin"]["bash"]) {
    cmdsStr = step["plugin"]["bash"].as<std::string>();
  } else if (step["plugin"]["sh"]) {
    cmdsStr = step["plugin"]["sh"].as<std::string>();
  } else {
    errorConsoleBox({std::format("No 'bash' or 'sh' script defined in plugin configuration")});
    invalidConfigurationDetected();
    throw std::invalid_argument("Script not found");
  }

  auto ss = std::stringstream{cmdsStr};
  while (getline(ss, line, '\n')) {
    line = replaceAll(line, "\"", "\\\"");
    if (!line.empty() && line.at(0) != '#') {
      cmds.push_back(line);
    }
  }

  data["STEP_NAME"]        = stepName(step);
  data["DOCKER_IMAGE"]     = stepDockerImage(step, "intmain/microci_nodejs:latest");
  data["FUNCTION_NAME"]    = sanitizeName(stepName(step));
  data["STEP_DESCRIPTION"] = stepDescription(step, "Execute Node.js commands");

  mMicroCI->Script() << "# microci_nodejs \n";
  beginFunction(data, envs);
  prepareRunDocker(data, envs, volumes);

  if (step["plugin"]["sh"]) {
    mMicroCI->Script() << inja::render(R"( \
        /bin/sh)",
                                       data);
  } else {
    mMicroCI->Script() << inja::render(R"( \
        /bin/bash)",
                                       data);
  }

  mMicroCI->Script() << inja::render(R"( -c "cd {{ WORKSPACE }})", data);
  copySshIfAvailable(step, data);

  for (const auto &cmd : cmds) {
    mMicroCI->Script() << std::format(" \\\n           && {} 2>&1", cmd);
  }
  mMicroCI->Script() << "\"\n";
  endFunction(data);
}

}  // namespace microci
