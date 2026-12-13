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

#include "GolangPluginStepParser.hpp"

#include <algorithm>
#include <fstream>

namespace microci {

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void GolangPluginStepParser::Parse(const YAML::Node &step) {
  auto cmdsStr             = std::string{};
  auto cmds                = std::vector<std::string>{};
  auto line                = std::string{};
  auto data                = mMicroCI->DefaultDataTemplate();
  auto volumes             = parseVolumes(step);
  auto envs                = parseEnvs(step);

  // Predefined go environment variables, overridable by the step `envs` key
  // or by global environment files. /tmp paths are writable by the container
  // user even when the step runs with run_as: user.
  //
  // HOME is set to /tmp (the image default, /, is not writable) so tools
  // that install or cache under $HOME work (git --global, linter caches).
  // PATH is prepended with $GOPATH/bin so binaries installed with
  // `go install` (e.g. github.com/kisielk/errcheck) can be located.
  auto hasEnv = [&envs](const std::string &name) {
    return std::any_of(envs.cbegin(), envs.cend(),
                       [&name](const EnvironmentVariable &env) { return env.name == name; });
  };
  if (!hasEnv("GOPATH")) {
    envs.insert(EnvironmentVariable{"GOPATH", "/tmp/gopath"});
  }
  if (!hasEnv("GOCACHE")) {
    envs.insert(EnvironmentVariable{"GOCACHE", "/tmp/gocache"});
  }
  if (!hasEnv("HOME")) {
    envs.insert(EnvironmentVariable{"HOME", "/tmp"});
  }
  if (!hasEnv("PATH")) {
    envs.insert(EnvironmentVariable{"PATH", "/tmp/gopath/bin:/go/bin:/usr/local/go/bin:"
                                                     "/usr/local/sbin:/usr/local/bin:"
                                                     "/usr/sbin:/usr/bin:/sbin:/bin"});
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
  data["DOCKER_IMAGE"]     = stepDockerImage(step, "golang:latest");
  data["FUNCTION_NAME"]    = sanitizeName(stepName(step));
  data["STEP_DESCRIPTION"] = stepDescription(step, "Golang build");

  mMicroCI->Script() << "# microci_golang \n";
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