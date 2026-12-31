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

#include "CppPluginStepParser.hpp"

#include <algorithm>
#include <fstream>

namespace microci {

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void CppPluginStepParser::Parse(const YAML::Node &step) {
  auto cmdsStr             = std::string{};
  auto cmds                = std::vector<std::string>{};
  auto line                = std::string{};
  auto data                = mMicroCI->DefaultDataTemplate();
  auto volumes             = parseVolumes(step);
  auto envs                = parseEnvs(step);
  data                     = parseRunAs(step, data, "user");
  data                     = parseNetwork(step, data, "none");
  data                     = parseDevices(step, data);
  tie(data, volumes, envs) = parseSsh(step, data, volumes, envs);

  // g++ only emits colored diagnostics when it detects a TTY; inside docker
  // the output is piped, so force colors unless the user already set
  // GCC_COLORS in the step or global environment (#80).
  if (std::none_of(envs.begin(), envs.end(),
                   [](const auto &env) { return env.name == "GCC_COLORS"; })) {
    envs.insert(EnvironmentVariable{"GCC_COLORS", "always"});
  }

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
  data["DOCKER_IMAGE"]     = stepDockerImage(step, "intmain/microci_cpp_compiler:latest");
  data["FUNCTION_NAME"]    = sanitizeName(stepName(step));
  data["STEP_DESCRIPTION"] = stepDescription(step, "C++ build");

  mMicroCI->Script() << "# microci_cpp_compiler \n";
  beginFunction(data, envs);
  prepareRunDocker(data, envs, volumes);

  if (step["plugin"]["sh"]) {
    mMicroCI->Script() << inja::render(R"( \
        /bin/sh)",
                                       data);
  } else if (step["plugin"]["bash"]) {
    mMicroCI->Script() << inja::render(R"( \
        /bin/bash)",
                                       data);
  } else {
    throw std::invalid_argument("No valid shell defined");
  }

  mMicroCI->Script() << inja::render(R"( -c "cd {{ WORKSPACE }})", data);

  copySshIfAvailable(step, data);

  for (auto cmd : cmds) {
    mMicroCI->Script() << std::format(" \\\n           && {} 2>&1", cmd);
  }
  mMicroCI->Script() << "\"\n";
  endFunction(data);
}
}  // namespace microci
