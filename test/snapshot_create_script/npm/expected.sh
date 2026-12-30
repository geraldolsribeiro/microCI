echo "┌─────────────────────────────────────────────────────────────────────┐"
echo "│                                ERROR                                │"
echo "├─────────────────────────────────────────────────────────────────────┤"
echo "│ The plugin 'npm' was not found at the step 'Install dependencies'   │"
echo "│ Plugin 'asciidoc'                                                   │"
echo "│ Plugin 'bash'                                                       │"
echo "│ Plugin 'beamer'                                                     │"
echo "│ Plugin 'clang-format'                                               │"
echo "│ Plugin 'clang-tidy'                                                 │"
echo "│ Plugin 'cpp'                                                        │"
echo "│ Plugin 'cppcheck'                                                   │"
echo "│ Plugin 'docker_build'                                               │"
echo "│ Plugin 'docmd'                                                      │"
echo "│ Plugin 'doxygen'                                                    │"
echo "│ Plugin 'fetch'                                                      │"
echo "│ Plugin 'flawfinder'                                                 │"
echo "│ Plugin 'git_deploy'                                                 │"
echo "│ Plugin 'git_publish'                                                │"
echo "│ Plugin 'golang'                                                     │"
echo "│ Plugin 'jfrog'                                                      │"
echo "│ Plugin 'mermaid'                                                    │"
echo "│ Plugin 'minio'                                                      │"
echo "│ Plugin 'mkdocs_material'                                            │"
echo "│ Plugin 'nodejs'                                                     │"
echo "│ Plugin 'pandoc'                                                     │"
echo "│ Plugin 'pikchr'                                                     │"
echo "│ Plugin 'plantuml'                                                   │"
echo "│ Plugin 'raspberry_pico'                                             │"
echo "│ Plugin 'sent'                                                       │"
echo "│ Plugin 'skip'                                                       │"
echo "│ Plugin 'template'                                                   │"
echo "│ Plugin 'unsafe'                                                     │"
echo "│ Plugin 'vhdl-format'                                                │"
echo "└─────────────────────────────────────────────────────────────────────┘"
echo "┌───────────────────────────────────────────────────────────┐"
echo "│                           ERROR                           │"
echo "├───────────────────────────────────────────────────────────┤"
echo "│ The plugin 'npm' was not found at the step 'Check code'   │"
echo "│ Plugin 'asciidoc'                                         │"
echo "│ Plugin 'bash'                                             │"
echo "│ Plugin 'beamer'                                           │"
echo "│ Plugin 'clang-format'                                     │"
echo "│ Plugin 'clang-tidy'                                       │"
echo "│ Plugin 'cpp'                                              │"
echo "│ Plugin 'cppcheck'                                         │"
echo "│ Plugin 'docker_build'                                     │"
echo "│ Plugin 'docmd'                                            │"
echo "│ Plugin 'doxygen'                                          │"
echo "│ Plugin 'fetch'                                            │"
echo "│ Plugin 'flawfinder'                                       │"
echo "│ Plugin 'git_deploy'                                       │"
echo "│ Plugin 'git_publish'                                      │"
echo "│ Plugin 'golang'                                           │"
echo "│ Plugin 'jfrog'                                            │"
echo "│ Plugin 'mermaid'                                          │"
echo "│ Plugin 'minio'                                            │"
echo "│ Plugin 'mkdocs_material'                                  │"
echo "│ Plugin 'nodejs'                                           │"
echo "│ Plugin 'pandoc'                                           │"
echo "│ Plugin 'pikchr'                                           │"
echo "│ Plugin 'plantuml'                                         │"
echo "│ Plugin 'raspberry_pico'                                   │"
echo "│ Plugin 'sent'                                             │"
echo "│ Plugin 'skip'                                             │"
echo "│ Plugin 'template'                                         │"
echo "│ Plugin 'unsafe'                                           │"
echo "│ Plugin 'vhdl-format'                                      │"
echo "└───────────────────────────────────────────────────────────┘"
echo "┌──────────────────────────────────────────────────────┐"
echo "│                        ERROR                         │"
echo "├──────────────────────────────────────────────────────┤"
echo "│ The plugin 'npm' was not found at the step 'Build'   │"
echo "│ Plugin 'asciidoc'                                    │"
echo "│ Plugin 'bash'                                        │"
echo "│ Plugin 'beamer'                                      │"
echo "│ Plugin 'clang-format'                                │"
echo "│ Plugin 'clang-tidy'                                  │"
echo "│ Plugin 'cpp'                                         │"
echo "│ Plugin 'cppcheck'                                    │"
echo "│ Plugin 'docker_build'                                │"
echo "│ Plugin 'docmd'                                       │"
echo "│ Plugin 'doxygen'                                     │"
echo "│ Plugin 'fetch'                                       │"
echo "│ Plugin 'flawfinder'                                  │"
echo "│ Plugin 'git_deploy'                                  │"
echo "│ Plugin 'git_publish'                                 │"
echo "│ Plugin 'golang'                                      │"
echo "│ Plugin 'jfrog'                                       │"
echo "│ Plugin 'mermaid'                                     │"
echo "│ Plugin 'minio'                                       │"
echo "│ Plugin 'mkdocs_material'                             │"
echo "│ Plugin 'nodejs'                                      │"
echo "│ Plugin 'pandoc'                                      │"
echo "│ Plugin 'pikchr'                                      │"
echo "│ Plugin 'plantuml'                                    │"
echo "│ Plugin 'raspberry_pico'                              │"
echo "│ Plugin 'sent'                                        │"
echo "│ Plugin 'skip'                                        │"
echo "│ Plugin 'template'                                    │"
echo "│ Plugin 'unsafe'                                      │"
echo "│ Plugin 'vhdl-format'                                 │"
echo "└──────────────────────────────────────────────────────┘"
#!/bin/bash
# ----------------------------------------------------------------------
# DON'T EDIT THIS FILE!
# ----------------------------------------------------------------------
# This bash script was generated by microCI v9.99.9
# based on the configuration files:
# - .microCI.yml   Pipeline steps
# - ~/.microCI.env Global environment variables, secrets, and other non-versioned information
# - .env           Project environment variables, secrets, and other non-versioned information
#
# The microCI documentation can be found at the website <https://microci.dev>.
#
# ----------------------------------------------------------------------
# Summary
# ----------------------------------------------------------------------
# The following steps are performed in this script:

# Path without linefeed
MICROCI_PWD=$(pwd -P | tr -d '\n')
export MICROCI_PWD

OS=$(uname -s)

# ----------------------------------------------------------------------
# Project banner
# ----------------------------------------------------------------------
{
  echo ""
  echo ""
  echo ""
  echo -e "[0;34m┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓[0m"
  echo -e "[0;34m┃                                                                    ┃[0m"
  echo -e "[0;34m┃                          ░░░░░░░░░░░░░░░░░                         ┃[0m"
  echo -e "[0;34m┃                          ░░░░░░░█▀▀░▀█▀░░░                         ┃[0m"
  echo -e "[0;34m┃                          ░░░█░█░█░░░░█░░░░                         ┃[0m"
  echo -e "[0;34m┃                          ░░░█▀▀░▀▀▀░▀▀▀░░░                         ┃[0m"
  echo -e "[0;34m┃                          ░░░▀░░░░░░░░░░░░░                         ┃[0m"
  echo -e "[0;34m┃                          ░░░░░░░░░░░░░░░░░                         ┃[0m"
  echo -e "[0;34m┃                           microCI v9.99.9                          ┃[0m"
  echo -e "[0;34m┃           Write your pipeline once. Execute it anywhere.           ┃[0m"
  echo -e "[0;34m┃                                                                    ┃[0m"
  echo -e "[0;34m┃                                                                    ┃[0m"
  echo -e "[0;34m┃                        https://microci.dev/                        ┃[0m"
  echo -e "[0;34m┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛[0m"
  echo -e "[0;34mbuild: TEST[0m"
  echo ""
  echo ""
} | tee .microCI.log

# ----------------------------------------------------------------------
# Bash configuration and redirections
# ----------------------------------------------------------------------
set -o posix
shopt -so pipefail

exec 5> .microCI.dbg
BASH_XTRACEFD="5"
PS4='Line $LINENO: '

# ----------------------------------------------------------------------
# Check if the dependencies are installed at the workstation
# ----------------------------------------------------------------------
command -v jq &> /dev/null ||
  {
    echo -e "[0;31mThe utility jq was not found in the system[0m"
    echo "[0;31mTry: [0;32msudo apt install jq"
    echo "[0;31mTry: [0;32mbrew install jq"
    exit 1
  }

command -v yq &> /dev/null ||
  {
    echo -e "[0;31mThe utility yq was not found in the system[0m"
    echo "[0;31mTry: [0;32msudo apt install yq"
    echo "[0;31mTry: [0;32msudo snap install yq"
    echo "[0;31mTry: [0;32mbrew install yq"
    exit 1
  }

command -v curl &> /dev/null ||
  {
    echo -e "[0;31mThe utility curl was not found in the system[0m"
    echo "[0;31mTry: [0;32msudo apt install curl"
    echo "[0;31mTry: [0;32mbrew install curl"
    exit 1
  }

command -v docker &> /dev/null ||
  {
    echo -e "[0;31mThe utility docker was not found in the system[0m"
    if [ "$OS" = "Darwin" ]; then
      echo "See page 'Install Docker Desktop on Mac' at"
      echo "https://docs.docker.com/desktop/setup/install/mac-install/"
    else
      distro_ids=$(. /etc/os-release 2> /dev/null && echo "${ID:-} ${ID_LIKE:-}")
      distro_url=""
      for distro in $distro_ids; do
        case "$distro" in
          ubuntu)
            distro_url="https://docs.docker.com/engine/install/ubuntu/"
            break
            ;;
          debian)
            distro_url="https://docs.docker.com/engine/install/debian/"
            break
            ;;
          fedora)
            distro_url="https://docs.docker.com/engine/install/fedora/"
            break
            ;;
          rhel | centos)
            distro_url="https://docs.docker.com/engine/install/rhel/"
            break
            ;;
          rocky | rockylinux)
            distro_url="https://docs.docker.com/engine/install/rockylinux/"
            break
            ;;
          almalinux)
            distro_url="https://docs.docker.com/engine/install/almalinux/"
            break
            ;;
          ol | oracle)
            distro_url="https://docs.docker.com/engine/install/oraclelinux/"
            break
            ;;
          raspbian)
            distro_url="https://docs.docker.com/engine/install/raspberry-pi-os/"
            break
            ;;
        esac
      done
      if [ -n "$distro_url" ]; then
        echo "See page 'Install Docker Engine on $distro' at"
        echo "$distro_url"
      else
        echo "See page 'Install Docker Engine' for your distribution at"
        echo "https://docs.docker.com/engine/install/"
      fi
    fi
    exit 1
  }

command -v ssh-keygen &> /dev/null ||
  {
    echo -e "[0;31mThe utility ssh-keygen was not found in the system[0m"
    echo "[0;31mTry: [0;32msudo apt install openssh-client"
    echo "[0;31mTry: [0;32mbrew install openssh"
    exit 1
  }

case "$OS" in
  "Linux")
    groups | grep -q docker || {
      echo -e "[0;31mPlease finish the docker installation adding your user to the docker group[0m"
      exit 1
    }
    ;;
  "Darwin") ;;
  *)
    echo "Running on an unknown operating system: $OS"
    exit 1
    ;;
esac

if [ ! -d ~/.ssh ]; then
  echo -e "[0;31mPlease set up SSH before using microCI[0m"
  echo "The ~/.ssh folder was not found"
  echo "[0;31mTry: [0;32mssh-keygen"
  exit 1
fi

if [ ! -f ~/.ssh/config ]; then
  echo -e "[0;31mPlease set up SSH before using microCI[0m"
  echo "The ~/.ssh/config file was not found"
  echo "Use the ~/.ssh/config file to pass options to hosts"
  echo "[0;31mTry: [0;32mtouch ~/.ssh/config"
  exit 1
fi

if [ ! -f ~/.ssh/id_rsa.pub -a ! -f ~/.ssh/id_ed25519.pub ]; then
  echo -e "[0;31mPlease set up SSH before using microCI[0m"
  echo "The ~/.ssh/id_rsa.pub file was not found"
  echo "The ~/.ssh/id_ed25519.pub file was not found"
  echo "Use the ssh-keygen command to set up your pair of keys"
  echo "Consider to use ED25519 SSH keys"
  echo "The book Practical Cryptography With Go suggests that ED25519 keys are more secure and performant than RSA keys."
  echo "OpenSSH 6.5 introduced ED25519 SSH keys in 2014, and they should be available on most operating systems."
  exit 1
fi

if [ ! -f ~/.ssh/known_hosts ]; then
  echo -e "[0;31mPlease set up SSH before using microCI[0m"
  echo "The ~/.ssh/known_hosts file was not found"
  echo "Populate it with the host keys of the git servers used by your pipeline,"
  echo "for example:"
  echo "[0;32mssh-keyscan github.com >> ~/.ssh/known_hosts[0m"
  echo "[0;32mchmod 644 ~/.ssh/known_hosts[0m"
  echo "Replace github.com with the hostname of your own git server"
  exit 1
fi

# Check for password protected SSH key
is_ssh_key_protected_by_password=YES
for key in ~/.ssh/id_rsa ~/.ssh/id_ed25519; do
  if [ -f $key ]; then
    ssh-keygen -y -P "" -f $key > /dev/null 2> /dev/null && is_ssh_key_protected_by_password=NO
  fi
done
if [ "$is_ssh_key_protected_by_password" = "YES" ]; then
  echo -e "[0;31mPlease use an SSH key not protected by password[0m"
  echo ""
  exit 1
fi

MICROCI_DB_JSON=/opt/microCI/db.json
MICROCI_STEP_NUMBER=0

function gitOrigin {
  git config --get remote.origin.url || echo "GIT ORIGIN NOT FOUND!"
}

function pwdRepoId {
  # Since JSON keys cannot start with a number, it is prefixed with an underscore
  echo "_$(echo "${MICROCI_PWD}" | md5sum)" | cut -b 1-7
}

function microCI_latest_download_URL_with_version {
  curl -s https://api.github.com/repos/geraldolsribeiro/microci/releases/latest |
    grep browser_download_url |
    grep -o -E "https://github.com/geraldolsribeiro/microCI/releases/download/(.*)/microCI"
}

function microCI_download_latest_binary {
  curl -fsSL https://github.com/geraldolsribeiro/microci/releases/latest/download/microCI -o /usr/bin/microCI
}

MICROCI_CACHE_FILE="${HOME}/.cache/microCI/docker-images.json"

function microCI_cache_key() {
  local key="$1"
  printf 'docker-image-%s' "$key" | md5sum | cut -c 1-12
}

function microCI_cache_get() {
  local key="$1"
  local cache_key
  cache_key=$(microCI_cache_key "$key")
  if [ -f "$MICROCI_CACHE_FILE" ]; then
    jq -r --arg key "$cache_key" '.[$key] // 0' "$MICROCI_CACHE_FILE" 2> /dev/null || echo 0
  else
    echo 0
  fi
}

function microCI_cache_set() {
  local key="$1"
  local value="$2"
  local cache_key
  local tmp_file
  cache_key=$(microCI_cache_key "$key")
  tmp_file="${MICROCI_CACHE_FILE}.$$"
  mkdir -p "$(dirname "$MICROCI_CACHE_FILE")"
  if [ -f "$MICROCI_CACHE_FILE" ]; then
    jq --arg key "$cache_key" --argjson value "$value" '.[$key] = $value' "$MICROCI_CACHE_FILE" > "$tmp_file"
  else
    jq -n --arg key "$cache_key" --argjson value "$value" '{($key): $value}' > "$tmp_file"
  fi
  mv "$tmp_file" "$MICROCI_CACHE_FILE"
}

function microCI_should_pull_docker_image() {
  local image="$1"
  local cache_hours="${MICROCI_DOCKER_PULL_CACHE_HOURS:-12}"
  local now
  local last_pull
  local ttl_seconds

  now=$(date +%s)
  ttl_seconds=$((cache_hours * 3600))
  last_pull=$(microCI_cache_get "$image")

  if [ $((now - last_pull)) -lt "$ttl_seconds" ] 2> /dev/null; then
    return 1
  fi

  microCI_cache_set "$image" "$now"
  return 0
}

function updateStepStatusJson {
  if [ -f "${MICROCI_DB_JSON}" ]; then
    local repoId=$1
    shift
    local stepNum=$1
    shift
    local status=$1
    shift
    local name=$1
    shift
    local ts
    #local id
    ts=$(date +%s)
    # id=$( echo "${repoId} ${stepName}" | md5sum | sed "s/^[0-9]\+//" | cut -b 1-6)
    # echo $( jq --arg id     "$id"     ".repos.$repoId.steps[$stepNum].id     = (\$id)"     ${MICROCI_DB_JSON} ) > ${MICROCI_DB_JSON}
    jq --arg name "$name" ".repos.$repoId.steps[$stepNum].name   = (\$name)" ${MICROCI_DB_JSON} \
      > /tmp/$$.tmp && mv /tmp/$$.tmp ${MICROCI_DB_JSON}
    jq --argjson ts "$ts" ".repos.$repoId.steps[$stepNum].ts     = (\$ts)" ${MICROCI_DB_JSON} \
      > /tmp/$$.tmp && mv /tmp/$$.tmp ${MICROCI_DB_JSON}
    jq --arg status "$status" ".repos.$repoId.steps[$stepNum].status = (\$status)" ${MICROCI_DB_JSON} \
      > /tmp/$$.tmp && mv /tmp/$$.tmp ${MICROCI_DB_JSON}
  fi
}

function resetStepStatusesJson {
  if [ -f "${MICROCI_DB_JSON}" ]; then
    local stepNum=0
    jq --arg origin "$(gitOrigin)" ".repos.$(pwdRepoId).origin = (\$origin)" ${MICROCI_DB_JSON} \
      > /tmp/$$.tmp && mv /tmp/$$.tmp ${MICROCI_DB_JSON}
    jq --arg status "unknown" ".repos.$(pwdRepoId).status = (\$status)" ${MICROCI_DB_JSON} \
      > /tmp/$$.tmp && mv /tmp/$$.tmp ${MICROCI_DB_JSON}
    jq --arg path "${MICROCI_PWD}" ".repos.$(pwdRepoId).path = (\$path)" ${MICROCI_DB_JSON} \
      > /tmp/$$.tmp && mv /tmp/$$.tmp ${MICROCI_DB_JSON}

    rm -f /tmp/$$.json

    yq -r .steps[].name "input.yml" |
      while IFS= read -r stepName; do
        updateStepStatusJson "$(pwdRepoId)" "${stepNum}" "unknown" "${stepName}"
        ((++stepNum))
      done
  fi
}

function setStepStatusOkJson {
  if [ -f "${MICROCI_DB_JSON}" ]; then
    updateStepStatusJson "$(pwdRepoId)" "${MICROCI_STEP_NUMBER}" "OK" "${MICROCI_STEP_NAME}"
  fi
}

function setStepStatusFailJson {
  if [ -f "${MICROCI_DB_JSON}" ]; then
    updateStepStatusJson "$(pwdRepoId)" "${MICROCI_STEP_NUMBER}" "FAIL" "${MICROCI_STEP_NAME}"
  fi
}

function setStepStatusSkipJson {
  if [ -f "${MICROCI_DB_JSON}" ]; then
    updateStepStatusJson "$(pwdRepoId)" "${MICROCI_STEP_NUMBER}" "SKIP" "${MICROCI_STEP_NAME}"
  fi
}

function reformatJson {
  if [ -f "${MICROCI_DB_JSON}" ]; then
    jq --sort-keys . ${MICROCI_DB_JSON} \
      > /tmp/$$.json && cat /tmp/$$.json > ${MICROCI_DB_JSON}
    rm -f /tmp/$$.json
  fi
}

function assert_fail() {
  # Print assert errors to stderr!
  echo "assert failed: \"$*\"" >&2
  _backtrace >&2

  # And crash immediately.
  kill -s USR1 ${TOP_PID}
}

function assert() {
  if [ $# -ne 1 ]; then
    assert_fail "assert called with wrong number of parameters!"
  fi

  if [ ! "$1" ]; then
    assert_fail "$1"
  fi
}

function assert_eq() {
  if [ $# -ne 2 ]; then
    assert_fail "assert_eq called with wrong number of parameters!"
  fi

  assert "${1} -eq ${2}"
}

function assert_function() {
  if [ $# -ne 1 ]; then
    assert_fail "assert_function called with wrong number of parameters!"
  fi

  local func=$1
  assert "\"$(type -t ${func})\" == \"function\""
}

resetStepStatusesJson
reformatJson

MICROCI_STEP_NUMBER=0

# Notification by Discord is not possible
echo 'Note: the first image pull may take a few minutes, depending on the image size and the network speed.'
if microCI_should_pull_docker_image 'node:16'; then
  echo 'Updating node:16 docker image...'
  docker pull node:16 --quiet
fi

# Execute steps in the pipeline
function main() {
  date >> .microCI.log

  step_install_dependencies
  step_check_code
  step_build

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
