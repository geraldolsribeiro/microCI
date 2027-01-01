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

#include "PluginStepParser.hpp"

#include <algorithm>

#include "MicroCI.hpp"

namespace microci {

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto PluginStepParser::IsValid() const -> bool { return mIsValid; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void PluginStepParser::invalidConfigurationDetected() { mIsValid = false; }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto PluginStepParser::parseRunAs(const YAML::Node &step, const json &data, const std::string &defaultValue) const
    -> json {
  auto data_      = data;
  data_["RUN_AS"] = defaultValue;
  data_["UID"]    = "$(id -u)";
  data_["GID"]    = "$(id -g)";

  if (step["run_as"]) {
    data_["RUN_AS"] = step["run_as"].as<std::string>();
  }

  if (step["uid"]) {
    data_["UID"] = step["uid"].as<std::string>();
  }

  if (step["gid"]) {
    data_["GID"] = step["gid"].as<std::string>();
  }

  return data_;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto PluginStepParser::parseNetwork(const YAML::Node &step, const json &data, const std::string &defaultValue) const
    -> json {
  auto data_              = data;
  data_["DOCKER_NETWORK"] = defaultValue;
  if (step["network"]) {
    data_["DOCKER_NETWORK"] = step["network"].as<std::string>();
  }
  return data_;
}

// ----------------------------------------------------------------------
// Priority of docker image used by pipeline step:
//
// 1. microCI.yml docker property
// 2. Plugin default
// 3. Global default
// ----------------------------------------------------------------------
auto PluginStepParser::stepDockerImage(const YAML::Node &step, const std::string &overrideDefaultImage,
                                       bool isAddToPullList) const -> std::string {
  bool isSkipPlugin = step["plugin"]["name"].as<std::string>() == "skip";

  // 3 - Global default
  std::string dockerImage = mMicroCI->DefaultDockerImage();

  // 2 - Plugin default
  if (!overrideDefaultImage.empty()) {
    dockerImage = overrideDefaultImage;
    if (not isSkipPlugin and isAddToPullList) {
      mMicroCI->AddDockerImage(mMicroCI->ReplaceDockerImage(overrideDefaultImage));
    }
  }

  // 1 - microCI.yml
  if (step["docker"]) {
    dockerImage = step["docker"].as<std::string>();
  }

  // Top-level registry.replace: exact replacement of the whole image name (#97)
  dockerImage = mMicroCI->ReplaceDockerImage(dockerImage);

  if (not isSkipPlugin and isAddToPullList) {
    mMicroCI->AddDockerImage(dockerImage);
  }
  return dockerImage;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto PluginStepParser::parseDevices(const YAML::Node &step, const json &data) const -> json {
  auto data_              = data;
  data_["DOCKER_DEVICES"] = json::array();
  data_["PRIVILEGED"]     = false;

  if (step["devices"] and step["devices"].IsSequence()) {
    std::transform(step["devices"].begin(), step["devices"].end(), std::back_inserter(data_["DOCKER_DEVICES"]),
                   [](const auto &dev) { return dev.template as<std::string>(); });
  }

  if (step["privileged"] and step["privileged"].IsScalar()) {
    data_["PRIVILEGED"] = step["privileged"].as<bool>();
  }

  return data_;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto PluginStepParser::stepDockerWorkspace(const YAML::Node &step, const std::string &workspace) const -> std::string {
  std::string dockerWorkspace = mMicroCI->DefaultWorkspace();

  if (!workspace.empty()) {
    dockerWorkspace = workspace;
  }

  if (step["workspace"]) {
    dockerWorkspace = step["workspace"].as<std::string>();
  }

  return dockerWorkspace;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto PluginStepParser::parseEnvs(const YAML::Node &step) const -> std::set<EnvironmentVariable> {
  auto ret = mMicroCI->DefaultEnvs();
  if (step["envs"] and step["envs"].IsMap()) {
    for (const auto &it : step["envs"]) {
      EnvironmentVariable env;
      env.name  = it.first.as<std::string>();
      env.value = it.second.as<std::string>();
      ret.insert(env);
    }
  }
  return ret;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void PluginStepParser::beginFunction(const json &data, const std::set<EnvironmentVariable> &envs) {
  mMicroCI->Script() << inja::render(R"(
# ----------------------------------------------------------------------
# {{ STEP_DESCRIPTION }}
# ----------------------------------------------------------------------
function step_{{ FUNCTION_NAME }}() {
  local SECONDS=0
  local MICROCI_STEP_NAME="{{STEP_NAME_PREFIX}}{{ STEP_NAME }}"
  local MICROCI_STEP_DESCRIPTION="{{ STEP_DESCRIPTION }}"
  local MICROCI_GIT_ORIGIN=$( git config --get remote.origin.url || echo "GIT ORIGIN NOT FOUND" )
  local MICROCI_GIT_COMMIT_SHA=$( git rev-parse --short HEAD || echo "GIT COMMIT HASH NOT FOUND")
  local MICROCI_GIT_COMMIT_MSG=$( git show -s --format=%s )
  local MICROCI_STEP_STATUS=":ok:"
  local MICROCI_STEP_SKIP="{{ MICROCI_STEP_SKIP }}"
  local MICROCI_STEP_DURATION=$SECONDS

  # Make step line with 60 characters
  local title="$(( MICROCI_STEP_NUMBER + 1 )) ${MICROCI_STEP_NAME}.............................................................."
  local title=${title:0:60}

  echo -ne "{{CYAN}}${title}{{CLEAR}}: "
)",
                                     data);
  for (auto env : envs) {
    mMicroCI->Script() << std::format("  local {}=\"{}\"\n", env.name, env.value);
  }

  auto stepIf = mMicroCI->CurrentStepIf();
  if (!stepIf.empty()) {
    auto guardData       = data;
    guardData["STEP_IF"] = stepIf;
    mMicroCI->Script() << inja::render(R"STEP_IF(
  # Step-level 'if' guard: skip the step when the condition is not met
  if ! ( {{ STEP_IF }} ); then
    echo -e "{{BLUE}}SKIP{{CLEAR}} (if condition not met)"
    setStepStatusSkipJson
    ((++MICROCI_STEP_NUMBER))
    return 0
  fi
)STEP_IF",
                                       guardData);
  }

  mMicroCI->Script() << inja::render(R"(
  {
    (
      set -e
)",
                                     data);
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void PluginStepParser::endFunction(const json &data) {
  // Step stdout and stderr go to .microCI.log (2>&1), so noise such as SSH
  // server banners from git fetch does not pollute the step status line.
  mMicroCI->Script() << inja::render(R"(
    )

    status=$?
    MICROCI_STEP_DURATION=$SECONDS
    echo "Status: ${status}"
    echo "Duration: ${MICROCI_STEP_DURATION}"
  } >> .microCI.log 2>&1

  # Notification at the terminal
  if [ "${MICROCI_STEP_SKIP}" = "yes" ]
  then
    echo -e "{{BLUE}}SKIP{{CLEAR}}"
    setStepStatusSkipJson
  elif [ "${status}" = "0" ]
  then
    echo -e "{{GREEN}}OK{{CLEAR}}"
    setStepStatusOkJson
  else
    echo -e "{{RED}}FAILED{{CLEAR}}"
    setStepStatusFailJson
    echo "See the complete log at .microCI.log"
    tail -50 .microCI.log
    exit 1
  fi

  ((++MICROCI_STEP_NUMBER))
)",
                                     data);

  auto envs       = mMicroCI->DefaultEnvs();
  auto webhookEnv = EnvironmentVariable{.name = "MICROCI_DISCORD_WEBHOOK", .value = ""};
  if (envs.count(webhookEnv)) {
    mMicroCI->Script() << inja::render(R"(
  # Notification via Discord
  # Use spycolor.com to get the color in decimal
  if [ "${status}" = "0" ]; then
    MICROCI_STEP_STATUS=":ok:"
    MICROCI_STEP_STATUS_COLOR=4382765
  else
    MICROCI_STEP_STATUS=":face_with_symbols_over_mouth:"
    MICROCI_STEP_STATUS_COLOR=16711680
  fi
  notify_discord
)",
                                       data);
  }

  mMicroCI->Script() << "}" << '\n';
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void PluginStepParser::prepareRunDocker(const json &data, const std::set<EnvironmentVariable> &envs,
                                        const std::set<DockerVolume> &volumes) {
  mMicroCI->Script() << inja::render(R"(
      echo ""
      echo ""
      echo ""
      echo "Step: {{ STEP_NAME }}"
      # shellcheck disable=SC2140,SC2046
      docker run)",
                                     data);

  if (std::string{data["RUN_AS"]} == "root") {
    // Nothing to add
  } else if (std::string{data["RUN_AS"]} == "user") {
    mMicroCI->Script() << inja::render(R"( \
        --user {{UID}}:{{GID}})",  // --user $(id -u):$(id -g))",
                                       data);
  }

  if (data.count("DOCKER_ENTRYPOINT")) {
    mMicroCI->Script() << inja::render(R"( \
        --entrypoint={{DOCKER_ENTRYPOINT}})",
                                       data);
  }

  if (data.count("DOCKER_DEVICES")) {
    mMicroCI->Script() << inja::render(R"( \
## for device in DOCKER_DEVICES
        --device {{ device }} \
## endfor)",
                                       data);
    // remove newline, backslash, and space from last entry
    mMicroCI->Script().seekp(-3, mMicroCI->Script().cur);
  }

  if (data.count("PRIVILEGED")) {
    if (data["PRIVILEGED"].get<bool>()) {
      mMicroCI->Script() << inja::render(R"( \
        --privileged)",
                                         data);
    }
  }

  mMicroCI->Script() << inja::render(R"( \
        --interactive \
        --attach stdout \
        --attach stderr \
        --rm \
        --name microci_{{ FUNCTION_NAME }}_{{ RANDOM_8 }} \
        --network {{ DOCKER_NETWORK }} \
        --workdir {{ WORKSPACE }})",
                                     data);

  for (auto &env : envs) {
    mMicroCI->Script() << std::format(R"( \
        --env {}="{}")",
                                      env.name, env.value);
  }

  for (const auto &vol : volumes) {
    mMicroCI->Script() << std::format(R"( \
        --volume "{}":"{}":{})",
                                      vol.source, vol.destination, vol.mode);
  }

  mMicroCI->Script() << inja::render(R"( \
        "{{ DOCKER_IMAGE }}")",
                                     data);
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
[[nodiscard]] auto PluginStepParser::parseSsh(const YAML::Node &step, const json &data,
                                              const std::set<DockerVolume> &volumes,
                                              const std::set<EnvironmentVariable> &envs) const
    -> std::tuple<json, std::set<DockerVolume>, std::set<EnvironmentVariable>> {
  auto sshMountForCopy = std::string{"${HOME}/.ssh"};
  auto sshKeyFormat    = std::string{"id_rsa"};
  auto volumes_        = volumes;
  auto data_           = data;
  auto envs_           = envs;

  // Set default ssh key name if environment variable is defined
  auto defSshKeyNameItem = std::ranges::find_if(
      envs, [](const EnvironmentVariable &e) -> bool { return e.name == "MICROCI_DEFAULT_SSH_KEY_NAME"; });
  if (defSshKeyNameItem != envs.end()) {
    sshKeyFormat = defSshKeyNameItem->value;
  }

  data_["SSH_COPY_TO"]   = std::string{};
  data_["SSH_COPY_FROM"] = "/.microCI_ssh";

  if (step["ssh"]) {
    // the folder specified by copy_from will be mounted at /.microCI_ssh
    if (step["ssh"]["copy_from"]) {
      sshMountForCopy = step["ssh"]["copy_from"].as<std::string>();
    }

    if (step["ssh"]["format"]) {
      sshKeyFormat = step["ssh"]["format"].as<std::string>();
    }

    if (step["ssh"]["copy_to"]) {
      data_["SSH_COPY_TO"] = step["ssh"]["copy_to"].as<std::string>();
    } else {
      // Disable strict host checking on request, for ephemeral CI environments
      // where host keys change frequently (#88). Less secure: use it only when
      // appropriate.
      auto strictHostChecking = true;
      if (step["ssh"]["strict_host_checking"]) {
        strictHostChecking = step["ssh"]["strict_host_checking"].as<bool>();
      }
      auto gitSshCommand = std::format(
          "ssh -i /.microCI_ssh/{} -F /.microCI_ssh/config -o UserKnownHostsFile=/.microCI_ssh/known_hosts",
          sshKeyFormat);
      if (!strictHostChecking) {
        gitSshCommand += " -o StrictHostKeyChecking=no";
      }
      envs_.insert(EnvironmentVariable{.name = "GIT_SSH_COMMAND", .value = gitSshCommand});
    }

    // Temporary mounting for copy
    DockerVolume vol;
    vol.destination = "/.microCI_ssh";
    vol.source      = sshMountForCopy;
    vol.mode        = "ro";
    volumes_.insert(vol);
  }
  return {data_, volumes_, envs_};
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void PluginStepParser::copySshIfAvailable(const YAML::Node &step, const json &data) {
  if (!step["ssh"] or !step["ssh"]["copy_to"]) {
    return;
  }

  mMicroCI->Script() << inja::render(R"( \
           && mkdir -p {{ SSH_COPY_TO }} 2>&1 \
           && cp -Rv {{ SSH_COPY_FROM }}/* {{ SSH_COPY_TO }} 2>&1 \
           && chmod 700 {{ SSH_COPY_TO }}/ 2>&1 \
           && chmod 600 {{ SSH_COPY_TO }}/id_* 2>&1 \
           && chmod 644 {{ SSH_COPY_TO }}/id_*.pub 2>&1)",
                                     data);
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto PluginStepParser::parseVolumes(const YAML::Node &step) const -> std::set<DockerVolume> {
  auto volumes = mMicroCI->DefaultVolumes();

  if (step["volumes"] && step["volumes"].IsSequence()) {
    for (const auto &volume : step["volumes"]) {
      DockerVolume vol;
      vol.destination = volume["destination"].as<std::string>();
      vol.source      = volume["source"].as<std::string>();
      if (volume["mode"]) {
        vol.mode = volume["mode"].as<std::string>();
      } else {
        vol.mode = "ro";
      }
      volumes.insert(vol);
    }
  }

  return volumes;
}

}  // namespace microci
