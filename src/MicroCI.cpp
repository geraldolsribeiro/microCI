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

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <iostream>
#ifndef _WIN32
#include <pwd.h>
#endif
#include <sys/types.h>
#include <unistd.h>

#include "3rd/inja.hpp"

//

#include "MicroCI.hpp"
#include "sh/MicroCI.hpp"
#include "sh/NotifyDiscord.hpp"

// Resolve forward definition
#include "PluginStepParser.hpp"
#include "SkipPluginStepParser.hpp"

namespace microci {

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
MicroCI::MicroCI() : mDefaultDockerImage("debian:stable-slim"), mDefaultWorkspace("/microci_workspace") {}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
MicroCI::~MicroCI() {
  // verificar se precisa deletar mPluginParserMap
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::IsValid() const -> bool { return mIsValid; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::invalidConfigurationDetected() { mIsValid = false; }

namespace {

// True when the step-level 'if' node is a scalar whose unquoted value is
// 'false' (quoted or bare), i.e. the step always skips at runtime.
auto isStaticFalseIf(const YAML::Node &node) -> bool {
  if (!node || !node.IsScalar()) {
    return false;
  }
  std::string value{node.Scalar()};
  if (value.size() >= 2 &&
      ((value.front() == '\'' && value.back() == '\'') || (value.front() == '"' && value.back() == '"'))) {
    value = value.substr(1, value.size() - 2);
  }
  const auto first = value.find_first_not_of(" \t");
  if (first == std::string::npos) {
    return false;
  }
  const auto last = value.find_last_not_of(" \t");
  value           = value.substr(first, last - first + 1);
  std::transform(value.begin(), value.end(), value.begin(),
                 [](unsigned char c) -> char { return static_cast<char>(std::tolower(c)); });
  return value == "false";
}

}  // namespace

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::List(const std::string &fileName) const -> std::string {
  std::string ret;
  YAML::Node CI;

  try {
    CI = YAML::LoadFile(fileName);
    if (CI["steps"].IsSequence()) {
      std::size_t number = 1;
      for (auto step : CI["steps"]) {
        auto name   = step["name"].as<std::string>();
        auto plugin = step["plugin"]["name"].as<std::string>();
        auto hhh    = std::hash<std::string>{}(name) & 0xffff;
        std::string decorator{};

        if (step["only"]) {
          decorator = "[ONLY]";
        }
        if (plugin == "unsafe") {
          decorator = "[UNSAFE]";
        }
        if (plugin == "skip" || isStaticFalseIf(step["if"])) {
          decorator = "[SKIP]";
        }

        if (decorator.empty()) {
          ret +=
              std::format("\033[32m{:>2} \033[36m{:04x} \033[32m{} \033[33m{}\033[0m\n", number++, hhh, name, plugin);
        } else {
          ret += std::format("\033[32m{:>2} \033[36m{:04x} \033[7;32m{}\033[0m \033[32m{} \033[33m{}\033[0m\n",
                             number++, hhh, decorator, name, plugin);
        }
      }
    }
  } catch (const YAML::BadFile &e) {
    errorConsoleBox({std::format("Failure loading the file .microCI.yml"), e.what()});
  } catch (const YAML::ParserException &e) {
    errorConsoleBox({std::format("Failure parsing the file .microCI.yml"), e.what()});
  }

  return ret;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::ActivityDiagram(const std::string &fileName) const -> std::string {
  std::string ret;
  YAML::Node CI;

  try {
    CI = YAML::LoadFile(fileName);

    if (CI["steps"].IsSequence()) {
      std::string beginDiagram{R"(

' Generated Diagram! Do not edit
@startuml
start
)"};
      std::string endDiagram{R"(
stop
@enduml
)"};
      ret += beginDiagram;
      ret += "partition \"Main pipeline\" {\n";
      for (auto step : CI["steps"]) {
        if (!step["only"]) {
          std::string stereotype{"<<procedure>>"};
          std::string plugin{"No plugin name available"};
          if (step["plugin"] and step["plugin"]["name"]) {
            plugin = step["plugin"]["name"].as<std::string>();
            if (plugin == "fetch") {
              stereotype = "<<input>>";
            }
          }
          std::string description{"No description available"};
          if (step["description"]) {
            description = step["description"].as<std::string>();
          }

          ret += std::format(":{}; {}\n", step["name"].as<std::string>(), stereotype);
          ret += std::format("floating note left: {}\n", plugin);
          ret += std::format("floating note right: {}\n\n", description);
        }
      }
      ret += "}\n";
      ret += endDiagram;

      for (auto step : CI["steps"]) {
        if (step["only"]) {
          std::string stereotype{"<<procedure>>"};
          std::string plugin{"No plugin name available"};
          if (step["plugin"] and step["plugin"]["name"]) {
            plugin = step["plugin"]["name"].as<std::string>();
            if (plugin == "fetch") {
              stereotype = "<<input>>";
            }
          }
          std::string description{"No description available"};
          if (step["description"]) {
            description = step["description"].as<std::string>();
          }

          ret += beginDiagram;
          ret += "partition \"Alternative flow\" {\n";
          ret += std::format(":{}; {}\n", step["name"].as<std::string>(), stereotype);
          ret += std::format("floating note left: {}\n", plugin);
          ret += std::format("floating note right: {}\n\n", description);
          ret += "}\n";
          ret += endDiagram;
        }
      }
    }
  } catch (const YAML::BadFile &e) {
    errorConsoleBox({std::format("Failure loading the file .microCI.yml"), e.what()});
  } catch (const YAML::ParserException &e) {
    errorConsoleBox({std::format("Failure parsing the file .microCI.yml"), e.what()});
  }

  return ret;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::RegisterPlugin(const std::string &name, std::shared_ptr<PluginStepParser> pluginStepParser) {
  mPluginParserMap[name] = pluginStepParser;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::PluginNames() const -> std::set<std::string> {
  std::set<std::string> ret;
  for (const auto &[key, _] : mPluginParserMap) {
    ret.insert(key);
  }
  return ret;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::Script() -> std::stringstream & {
  if (IsValid()) {
    return mScript;
  }
  throw std::runtime_error("Invalid configuration detected");
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::DefaultDockerImage() const -> const std::string & { return mDefaultDockerImage; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::DefaultWorkspace() const -> const std::string & { return mDefaultWorkspace; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::SetEnvironmentVariable(const EnvironmentVariable &env) { mEnvs.insert(env); }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::SetAltHome(const std::string &altHome) { mAltHome = altHome; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::SetOnlyStep(const std::string &onlyStep) { mOnlyStep = onlyStep; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::SetOnlyStepNumber(const std::set<std::size_t> &onlyStepNumbers) { mOnlyStepNumbers = onlyStepNumbers; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::SetOnlyStepHash(const std::string &fileName, const std::string &hh) {
  YAML::Node CI;
  try {
    CI = YAML::LoadFile(fileName);
    if (CI["steps"].IsSequence()) {
      std::size_t number = 1;
      mOnlyStepNumbers.clear();
      for (auto step : CI["steps"]) {
        auto name = step["name"].as<std::string>();
        auto hhi  = std::format("{:04x}", std::hash<std::string>{}(name) & 0xffff);
        if (hh == hhi) {
          mOnlyStepNumbers.insert(number);
          return;
        }
        number++;
      }
      throw std::invalid_argument(std::format("Invalid step hash: {}", hh));
    }
  } catch (const YAML::BadFile &e) {
    errorConsoleBox({std::format("Failure loading the file .microCI.yml"), e.what()});
  } catch (const YAML::ParserException &e) {
    errorConsoleBox({std::format("Failure parsing the file .microCI.yml"), e.what()});
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::SetAppendLog(const bool appendLog) { mAppendLog = appendLog; }

void MicroCI::SetIgnoreDockerImageCache(const bool ignoreDockerImageCache) {
  mIgnoreDockerImageCache = ignoreDockerImageCache;
}

void MicroCI::SetSkipPlugins(const std::set<std::string> &skipPlugins) {
  mSkipPlugins = skipPlugins;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::ToString() const -> std::string {
  if (IsValid()) {
    return mScript.str();
  }
  throw std::runtime_error("Invalid configuration detected");
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::AddDockerImage(const std::string &image) { mDockerImages.insert(image); }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::ReplaceDockerImage(const std::string &image) const -> std::string {
  // Top-level registry.replace: exact whole-name substitution; unmatched names pass through unchanged.
  const auto it = mRegistryReplace.find(image);
  return it == mRegistryReplace.end() ? image : it->second;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::LoadEnvironmentFromYamlFile(const std::string &fileName) {
  if (std::filesystem::exists(fileName)) {
    auto dotEnv = YAML::LoadFile(fileName);
    if (dotEnv.size() == 0) {
      errorConsoleBox({std::format("The file {} was found but it has no valid configuration", fileName)});
      invalidConfigurationDetected();
      // return false;
    }
    for (auto it : dotEnv) {
      EnvironmentVariable env;
      env.name  = it.first.as<std::string>();
      env.value = it.second.as<std::string>();
      mEnvs.insert(env);
    }
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::LoadEnvironmentFromEnvFile(const std::string &fileName) {
  if (std::filesystem::exists(fileName)) {
    std::ifstream envFile(fileName);
    std::string line;
    while (getline(envFile, line)) {
      auto firstNonWhitespace = line.find_first_not_of(" \t\r\n");
      if (firstNonWhitespace == std::string::npos or line[firstNonWhitespace] == '#') {
        continue;
      }

      auto eqPos = line.find_first_of("=");
      if (eqPos == std::string::npos) {
        continue;
      }

      if (eqPos <= firstNonWhitespace) {
        continue;
      }

      auto nameEnd = line.find_last_not_of(" \t\r\n", eqPos - 1);
      if (nameEnd == std::string::npos or nameEnd < firstNonWhitespace) {
        continue;
      }

      EnvironmentVariable env;
      env.name  = line.substr(firstNonWhitespace, nameEnd - firstNonWhitespace + 1);
      env.value = line.substr(eqPos + 1);
      mEnvs.insert(env);
    }
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::ReadConfig(const std::string &fileName) -> bool {
  YAML::Node CI;

  try {
    CI = YAML::LoadFile(fileName);

    // Global environment configuration
    if (mAltHome.empty()) {
#ifdef _WIN32
      const char *home = std::getenv("USERPROFILE");
      if (home) {
        auto globalEnvironmentFilename = std::format("{}\\.microCI.env", home);
        LoadEnvironmentFromEnvFile(globalEnvironmentFilename);
      }
#else
      const char *home = std::getenv("HOME");
      if (home) {
        auto globalEnvironmentFilename = std::format("{}/.microCI.env", home);
        LoadEnvironmentFromEnvFile(globalEnvironmentFilename);
      } else {
        struct passwd *pw = getpwuid(getuid());
        if (pw) {
          auto globalEnvironmentFilename = std::format("{}/.microCI.env", pw->pw_dir);
          LoadEnvironmentFromEnvFile(globalEnvironmentFilename);
        }
      }
#endif
    } else {
      auto globalEnvironmentFilename = std::format("{}/.microCI.env", mAltHome);
      LoadEnvironmentFromEnvFile(globalEnvironmentFilename);
    }

    // Start with global environment variables
    if (CI["envs"] and CI["envs"].IsMap()) {
      for (auto it : CI["envs"]) {
        EnvironmentVariable env;
        env.name  = it.first.as<std::string>();
        env.value = it.second.as<std::string>();
        mEnvs.insert(env);
      }
    }

    mYamlFilename = fileName;

    LoadEnvironmentFromYamlFile(".env.yml");
    LoadEnvironmentFromEnvFile(".env");

  } catch (const YAML::BadFile &e) {
    errorConsoleBox({std::format("Failure loading the file .microCI.yml"), e.what()});
    invalidConfigurationDetected();
    return false;
  } catch (const YAML::ParserException &e) {
    errorConsoleBox({std::format("Failure parsing the file .microCI.yml"), e.what()});
    invalidConfigurationDetected();
    return false;
  }

  initBash(CI);

  // Sub-pipeline orchestration mode: a top-level 'subpipelines:' key replaces 'steps:'.
  // The generated script enters each sub-directory (pushd), runs `microCI | bash`
  // there (binary resolved from PATH) and returns (popd). The parent fails as soon
  // as any sub-pipeline exits non-zero.
  if (CI["subpipelines"]) {
    if (CI["steps"]) {
      errorConsoleBox({"The 'subpipelines' and 'steps' keys are mutually exclusive.",
                       "",
                       "Use 'subpipelines:' to orchestrate other .microCI.yml files,",
                       "or 'steps:' to define the pipeline steps, but not both at once."});
      invalidConfigurationDetected();
      return false;
    }
    buildSubpipelinesScript(CI);
    return mIsValid;
  }

  // Imagem docker global (opcional)
  if (CI["docker"].IsScalar()) {
    mDefaultDockerImage = CI["docker"].as<std::string>();
  }

  // Top-level registry.replace: exact replacement of whole docker image names (#97)
  if (CI["registry"].IsMap() and CI["registry"]["replace"].IsMap()) {
    for (const auto &entry : CI["registry"]["replace"]) {
      mRegistryReplace[entry.first.as<std::string>()] = entry.second.as<std::string>();
    }
  }

  if (!mOnlyStep.empty()) {
    // FIXME: Check whether it exists
    for (auto step : CI["steps"]) {
      if (!step["plugin"] or !step["plugin"]["name"]) {
        throw std::invalid_argument(std::format("Plugin not defined at the step '{}'", step["name"].as<std::string>()));
      }
      if (step["only"] and step["only"].as<std::string>() == mOnlyStep) {
        parsePluginStep(step);
        mScript << "# Execute only this step" << std::endl;
        mScript << "step_" << sanitizeName(step["name"].as<std::string>()) << std::endl;
        mScript << "exit 0;" << std::endl;
      }
    }
  } else {
    if (CI["steps"].IsSequence()) {
      std::size_t stepNumber = 1;
      for (auto step : CI["steps"]) {
        if (!step["plugin"] or !step["plugin"]["name"]) {
          throw std::invalid_argument(
              std::format("Plugin not defined at the step '{}'", step["name"].as<std::string>()));
        }
        // #96: with --number/--hash only the selected steps run, so the
        // others are not parsed at all: no dead code in the generated
        // script and no docker image pulled for steps that never execute.
        if (!mOnlyStepNumbers.empty() and mOnlyStepNumbers.count(stepNumber) == 0) {
          stepNumber++;
          continue;
        }
        // #79: -s/--skip-plugin temporarily skips the listed plugins: the
        // step becomes a no-op, exactly like an 'only:' skip, and its docker
        // image is not pulled.
        // #84: an explicit --number/--hash selection overrides the 'only:'
        // gate: the user asked for this specific step, so it runs even when
        // tagged 'only:'. Reaching this point with a non-empty
        // mOnlyStepNumbers means the step passed the selection filter above.
        const auto pluginName       = step["plugin"]["name"].as<std::string>();
        const bool isOnlyGateActive = step["only"] and mOnlyStepNumbers.empty();
        if (isOnlyGateActive or (!mSkipPlugins.empty() and mSkipPlugins.count(pluginName) > 0)) {
          SkipPluginStepParser skipPluginStepParser{this};
          skipPluginStepParser.Parse(step);
        } else {
          parsePluginStep(step);
        }
        stepNumber++;
      }

      // #96: the global default image is pulled only when a step actually
      // resolves to it (stepDockerImage registers it); no unconditional pull.

      if (mDockerImages.size()) {
        mScript << "echo 'Note: the first image pull may take a few minutes,'" << std::endl;
        mScript << "echo 'depending on the image size and the network speed.'" << std::endl;
        for (const auto &dockerImage : mDockerImages) {
          if (mIgnoreDockerImageCache) {
            mScript << std::format("echo 'Updating {} docker image...'\n", dockerImage);
            mScript << std::format("docker pull {} --quiet\n", dockerImage);
          } else {
            mScript << std::format("  if microCI_should_pull_docker_image '{}'; then\n", dockerImage);
            mScript << std::format("    echo 'Updating {} docker image...'\n", dockerImage);
            mScript << std::format("    docker pull {} --quiet\n", dockerImage);
            mScript << "  fi\n";
          }
        }
      }

      mScript << R"(

# Execute steps in the pipeline
function main() {
  date >> .microCI.log

)";
      stepNumber = 1;
      for (auto step : CI["steps"]) {
        auto name = step["name"].as<std::string>();
        if (!mOnlyStepNumbers.empty() and mOnlyStepNumbers.count(stepNumber) == 0) {
          stepNumber++;
          continue;
        }
        mScript << "  step_" << sanitizeName(name) << std::endl;
        stepNumber++;
      }
      mScript << R"(
  date >> .microCI.log
}

# Entry point
main

# Usage
# -----
#
# To execute this workflow inside a terminal use the following command:
# microCI | bash
#
# To save the workflow as a bash script just redirect the output to a file:
# microCI > build.sh

)";
    }
  }
  return true;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::parsePluginStep(const YAML::Node &step) {
  mCurrentStepIf.clear();
  auto pluginName = step["plugin"]["name"].as<std::string>();

  if (mPluginParserMap.count(pluginName)) {
    if (step["if"]) {
      if (!step["if"].IsScalar()) {
        errorConsoleBox({std::format("The 'if' property at the step '{}' must be a single-line string",
                                     step["name"].as<std::string>())});
        invalidConfigurationDetected();
        return;
      }
      auto expression          = step["if"].as<std::string>();
      const auto firstNonBlank = expression.find_first_not_of(" \t");
      if (firstNonBlank == std::string::npos) {
        expression.clear();
      } else {
        const auto lastNonBlank = expression.find_last_not_of(" \t");
        expression              = expression.substr(firstNonBlank, lastNonBlank - firstNonBlank + 1);
      }
      if (expression.empty() || expression == "true") {
        // No guard: the step always runs
      } else if (expression == "false") {
        mCurrentStepIf = "false";
      } else {
        try {
          mCurrentStepIf = translateStepIf(expression);
        } catch (const std::invalid_argument &e) {
          errorConsoleBox(
              {std::format("Invalid 'if' property at the step '{}'", step["name"].as<std::string>()), e.what()});
          invalidConfigurationDetected();
          return;
        }
      }
    }
    mPluginParserMap.at(pluginName)->Parse(step);
    if (!mPluginParserMap.at(pluginName)->IsValid()) {
      invalidConfigurationDetected();
    }
    return;
  } else {
    auto name = step["name"].as<std::string>();
    std::vector<std::string> msgs;
    msgs.push_back(std::format("The plugin '{}' was not found at the step '{}'", pluginName, name));
    for (const auto &p : mPluginParserMap) {
      msgs.push_back(std::format("Plugin '{}'", p.first));
    }
    errorConsoleBox(msgs);
    return;
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::DefaultVolumes() -> std::set<DockerVolume> {
  std::set<DockerVolume> volumes{{"/microci_workspace", "${MICROCI_PWD}", "rw"}};
  return volumes;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::DefaultEnvs() const -> const std::set<EnvironmentVariable> & { return mEnvs; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto MicroCI::DefaultDataTemplate() const -> json {
  json data;
  data["VERSION"]           = std::format("v{}       ", microCI_version).substr(0, 10);
  // Centered "build: <git describe>" line printed below the welcome box when
  // the build info is available (inja treats empty strings as truthy, so the
  // section is gated on an explicit boolean).
  const auto buildLabel     = buildInfoLabel();
  data["BUILD_INFO"]        = buildLabel.empty() ? std::string{} : std::format("{:^70}", buildLabel);
  data["BUILD_INFO_ON"]     = !buildLabel.empty();
  data["WORKSPACE"]         = mDefaultWorkspace;
  data["DOCKER_NETWORK"]    = "none";
  data["DOCKER_IMAGE"]      = mDefaultDockerImage;
  data["RUN_AS"]            = "root";
  data["MICROCI_STEP_SKIP"] = "no";
  data["MICROCI_YAML"]      = mYamlFilename;

  data["CLEAR"]          = "\033[0m";
  data["BOLD"]           = "\033[1m";
  data["ITALIC"]         = "\033[3m";
  data["UNDERLINE"]      = "\033[4m";
  data["STRIKETHROUGH"]  = "\033[9m";
  data["RED"]            = "\033[0;31m";
  data["GREEN"]          = "\033[0;32m";
  data["YELLOW"]         = "\033[0;33m";
  data["BLUE"]           = "\033[0;34m";
  data["PURPLE"]         = "\033[0;35m";
  data["CYAN"]           = "\033[0;36m";
  data["PURPLE_BOLD"]    = "\033[1;35m";
  data["PURPLE_INTENSE"] = "\033[0;95m";

  data["STEP_NAME_PREFIX"] = "";

  data["APPEND_LOG_TEE_FLAG"] = mAppendLog ? " -a" : "";

#ifdef __APPLE__
  data["RANDOM_8"] = "$(uuidgen | head -c 8)";
#endif

#ifdef __linux__
  data["RANDOM_8"] = "$(head -c 8 /proc/sys/kernel/random/uuid)";
#endif

  return data;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::initBash(const YAML::Node &CI) {
  auto data = DefaultDataTemplate();

  std::stringstream stepsComments;

  if (CI["steps"] and CI["steps"].IsMap()) {
    for (auto step : CI["steps"]) {
      if (step["only"]) {
        continue;
      }
      if (step["name"]) {
        stepsComments << "# Step: " << step["name"].as<std::string>() << "\n";
      }
      if (step["description"]) {
        stepsComments << "#       " << step["description"].as<std::string>() << "\n\n";
      }
    }
  }
  data["STEPS_COMMENTS"] = stepsComments.str();

  if (!mOnlyStepNumbers.empty()) {
    data["MICROCI_STEP_NUMBER"] = *mOnlyStepNumbers.begin() - 1;
  } else {
    data["MICROCI_STEP_NUMBER"] = 0;
  }

  auto scriptMicroCI = std::string{reinterpret_cast<const char *>(___sh_MicroCI_sh), ___sh_MicroCI_sh_len};
  mScript << inja::render(scriptMicroCI, data) << std::endl;

  auto envs       = DefaultEnvs();
  auto webhookEnv = EnvironmentVariable{"MICROCI_DISCORD_WEBHOOK", ""};
  if (envs.count(webhookEnv)) {
    auto scriptNotifyDiscord =
        std::string{reinterpret_cast<const char *>(___sh_NotifyDiscord_sh), ___sh_NotifyDiscord_sh_len};

    mScript << inja::render(scriptNotifyDiscord, data) << std::endl;
  } else {
    mScript << "# Notification by Discord is not possible" << std::endl;
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void MicroCI::buildSubpipelinesScript(const YAML::Node &CI) {
  const auto &subpipelines = CI["subpipelines"];

  if (!subpipelines.IsSequence() or subpipelines.size() == 0) {
    errorConsoleBox({"The 'subpipelines' key must be a non-empty list of sub-pipelines.",
                     "",
                     "Example:",
                     "  subpipelines:",
                     "    - dir: some/folder",
                     "      params: -O my_only_step",
                     "    - dir: another/folder"});
    invalidConfigurationDetected();
    return;
  }

  mScript << R"(
# Execute sub-pipelines in the pipeline
function main() {
  date >> .microCI.log

)";

  for (const auto &entry : subpipelines) {
    if (!entry["dir"] or !entry["dir"].IsScalar() or entry["dir"].as<std::string>().empty()) {
      errorConsoleBox({"Every sub-pipeline entry requires a non-empty 'dir' property.",
                       "",
                       "Example:",
                       "  subpipelines:",
                       "    - dir: some/folder"});
      invalidConfigurationDetected();
      return;
    }
    const auto dir = entry["dir"].as<std::string>();

    // 'params' is optional: a verbatim fragment of microCI CLI arguments
    // (e.g. '-O my_only_step'). Trimmed of surrounding whitespace.
    auto params = std::string{};
    if (entry["params"]) {
      if (!entry["params"].IsScalar()) {
        errorConsoleBox({std::format("The 'params' property of the sub-pipeline '{}' must be a single-line string", dir)});
        invalidConfigurationDetected();
        return;
      }
      params = entry["params"].as<std::string>();
      const auto firstNonBlank = params.find_first_not_of(" \t");
      if (firstNonBlank == std::string::npos) {
        params.clear();
      } else {
        const auto lastNonBlank = params.find_last_not_of(" \t");
        params                  = params.substr(firstNonBlank, lastNonBlank - firstNonBlank + 1);
      }
    }

    // Fail-fast validation: the directory must exist and carry its own .microCI.yml.
    const auto dirPath = std::filesystem::path{dir};
    if (!std::filesystem::exists(dirPath)) {
      errorConsoleBox({std::format("The sub-pipeline directory '{}' was not found", dir)});
      invalidConfigurationDetected();
      return;
    }
    if (!std::filesystem::is_directory(dirPath)) {
      errorConsoleBox({std::format("The sub-pipeline path '{}' is not a directory", dir)});
      invalidConfigurationDetected();
      return;
    }
    if (!std::filesystem::exists(dirPath / ".microCI.yml")) {
      errorConsoleBox({std::format("The sub-pipeline directory '{}' does not contain a '.microCI.yml' file", dir)});
      invalidConfigurationDetected();
      return;
    }

    mScript << "  # ---- Sub-pipeline: " << dir << " ----" << std::endl;
    // "Torn ticket stub" framing: the heavy top stub (with the U+2507 heavy
    // triple-dash vertical, suggesting the box continues) opens the sub-pipeline,
    // the heavy bottom stub closes it. Message lines are left-open (no right
    // vertical, no padding). The border width matches the microCI banner (see
    // sh/MicroCI.sh): 68 heavy horizontal characters between the corners.
    const auto enterMsg = std::format(">>> Entering '{}'", dir);
    const auto leftMsg = std::format("<<< Left '{}'", dir);
    constexpr std::size_t kStubBarWidth = 68;  // microCI banner border width.
    std::string bar;
    bar.reserve(kStubBarWidth * 3);  // U+2501 is 3 bytes in UTF-8
    for (std::size_t i = 0; i < kStubBarWidth; ++i) {
      bar += "━";
    }
    const auto stubTop = std::format("┏{}┓", bar);
    const auto stubBottom = std::format("┗{}┛", bar);
    mScript << "  echo \"\"\n";
    mScript << std::format("  echo \"{}\"\n", stubTop);
    mScript << std::format("  echo \"┃ {}\"\n", enterMsg);
    mScript << "  echo \"┇\"\n";
    mScript << std::format("  pushd \"{}\" > /dev/null || {{ echo \"ERROR: cannot enter directory '{}'\" >&2; exit 1; }}\n", dir, dir);
    if (params.empty()) {
      mScript << "  microCI | bash\n";
    } else {
      mScript << std::format("  microCI {} | bash\n", params);
    }
    mScript << "  MICROCI_SUBPIPELINE_EXIT=$?\n";
    mScript << "  popd > /dev/null || exit 1\n";
    // Aggregate the sub-pipeline log into the top-level .microCI.log.
    mScript << std::format("  if [ -f \"{}/.microCI.log\" ]; then\n", dir);
    mScript << std::format("    {{ echo \"\"; echo \"========== Sub-pipeline log: {} ==========\"; cat \"{}/.microCI.log\"; }} >> .microCI.log\n", dir, dir);
    mScript << "  fi\n";
    mScript << "  if [ \"${MICROCI_SUBPIPELINE_EXIT}\" -ne 0 ]; then\n";
    mScript << std::format("    echo \"ERROR: sub-pipeline '{}' failed with exit code ${{MICROCI_SUBPIPELINE_EXIT}}\" >&2\n", dir);
    mScript << "    date >> .microCI.log\n";
    mScript << "    exit \"${MICROCI_SUBPIPELINE_EXIT}\"\n";
    mScript << "  fi\n";
    mScript << "  echo \"┇\"\n";
    mScript << std::format("  echo \"┃ {}\"\n", leftMsg);
    mScript << std::format("  echo \"{}\"\n", stubBottom);
    mScript << "  echo \"\"\n";
    mScript << "\n";
  }

  mScript << R"(
  date >> .microCI.log
}

# Entry point
main

# Usage
# -----
#
# To execute this workflow inside a terminal use the following command:
# microCI | bash
#
# To save the workflow as a bash script just redirect the output to a file:
# microCI > build.sh

)";
}

}  // namespace microci
