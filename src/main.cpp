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

// https://stackoverflow.com/questions/69806220/advice-needed-for-migration-of-low-level-openssl-api-to-high-level-openssl-apis

#include <algorithm>
#include <cctype>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <mutex>
#include <openssl/evp.h>
#include <set>
#include <sstream>
#include <thread>

#include "3rd/argh.h"
#include "3rd/httplib.h"
#include "3rd/inicpp.h"
#include "ConsoleBox.hpp"

// winbase.h renames SetEnvironmentVariable to its ANSI form (and cpp-httplib
// drags winbase.h into this translation unit via winsock2.h), which would
// break the MicroCI class member of the same name. Undo the rename.
#ifdef _WIN32
#ifdef SetEnvironmentVariable
#undef SetEnvironmentVariable
#endif
#endif

// Plugins
#include "AsciidocPluginStepParser.hpp"
#include "BashPluginStepParser.hpp"
#include "BeamerPluginStepParser.hpp"
#include "ClangFormatPluginStepParser.hpp"
#include "ClangTidyPluginStepParser.hpp"
#include "CppCheckPluginStepParser.hpp"
#include "CppPluginStepParser.hpp"
#include "DocmdPluginStepParser.hpp"
#include "DoxygenPluginStepParser.hpp"
#include "FetchPluginStepParser.hpp"
#include "FlawfinderPluginStepParser.hpp"
#include "GitDeployPluginStepParser.hpp"
#include "GitPublishPluginStepParser.hpp"
#include "GolangPluginStepParser.hpp"
#include "JFrogPluginStepParser.hpp"
#include "MinioPluginStepParser.hpp"
#include "MkdocsMaterialPluginStepParser.hpp"
#include "NodejsPluginStepParser.hpp"
#include "PandocPluginStepParser.hpp"
#include "PikchrPluginStepParser.hpp"
#include "PlantumlPluginStepParser.hpp"
#include "PluginStepParser.hpp"
#include "RaspberryPicoPluginStepParser.hpp"
#include "SentPluginStepParser.hpp"
#include "TemplatePluginStepParser.hpp"
#include "UnsafePluginStepParser.hpp"
#include "VHDLFormatPluginStepParser.hpp"

// Embedded web UI (generated from ../editor/index.html)
#include "editor/index.html.hpp"

// Configuration templates
#include "new/asciidoc.hpp"
#include "new/bash.hpp"
#include "new/beamer.hpp"
#include "new/clang-format.hpp"
#include "new/clang-format_config.hpp"
#include "new/clang-tidy.hpp"
#include "new/cpp.hpp"
#include "new/cppcheck.hpp"
#include "new/docker_build.hpp"
#include "new/docmd.hpp"
#include "new/doxygen.hpp"
#include "new/fetch.hpp"
#include "new/flawfinder.hpp"
#include "new/git_deploy.hpp"
#include "new/git_publish.hpp"
#include "new/gitlab-ci.hpp"
#include "new/golang.hpp"
#include "new/jfrog.hpp"
#include "new/mermaid.hpp"
#include "new/minio.hpp"
#include "new/mkdocs_material.hpp"
#include "new/mkdocs_material_config.hpp"
#include "new/nodejs.hpp"
#include "new/mkdocs_material_index.hpp"
#include "new/npm.hpp"
#include "new/pandoc.hpp"
#include "new/pikchr.hpp"
#include "new/plantuml.hpp"
#include "new/poppler.hpp"
#include "new/raspberry_pico.hpp"
#include "new/sent.hpp"
#include "new/skip.hpp"
#include "new/template.hpp"
#include "new/unsafe.hpp"
#include "new/vhdl-format.hpp"

// Help
#include "help/bash.hpp"
#include "help/beamer.hpp"
#include "help/clang-format.hpp"
#include "help/cpp.hpp"
#include "help/unsafe.hpp"
// #include "help/clang-format_config.hpp"
#include "help/asciidoc.hpp"
#include "help/clang-tidy.hpp"
#include "help/cppcheck.hpp"
#include "help/default_docker_images.hpp"
#include "help/docker_build.hpp"
#include "help/docmd.hpp"
#include "help/doxygen.hpp"
#include "help/fetch.hpp"
#include "help/flawfinder.hpp"
#include "help/git_deploy.hpp"
#include "help/git_publish.hpp"
// #include "help/gitlab-ci.hpp"
#include "help/golang.hpp"
#include "help/jfrog.hpp"
#include "help/mermaid.hpp"
#include "help/minio.hpp"
#include "help/mkdocs_material.hpp"
#include "help/mkdocs_material_config.hpp"
#include "help/nodejs.hpp"
// #include "help/mkdocs_material_index.hpp"
#include "help/npm.hpp"
#include "help/pandoc.hpp"
#include "help/pikchr.hpp"
#include "help/plantuml.hpp"
#include "help/poppler.hpp"
#include "help/raspberry_pico.hpp"
#include "help/sent.hpp"
#include "help/skip.hpp"
#include "help/template.hpp"
#include "help/vhdl-format.hpp"

// External libraries fetch help
#include "help/external.hpp"

// main class
#include "MicroCI.hpp"

using namespace microci;

auto commandLineValidOptions() -> std::set<std::string> {
  return {
      "A", "activity-diagram",
      "a", "append-log",
      "c", "config",
      "D", "update-dev",
      "editor",
      "e", "external",
      "h", "help",
      "H", "home",
      "i", "input",
      "ignore-cache",
      "latest",
      "l", "list",
      "log-level",
      "n", "new",
      "N", "number",
      "O", "only",
      "s", "skip-plugin",
      "S", "stop",
      "T", "test-config",
      "U", "update-db",
      "u", "update",
      "V", "version",
      "x", "hash",
      "X", "uninstall",
  };
};

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto help() -> std::string {
  std::string mainHelp = R"(
Options:
  -h,--help                Print this help
  -h,--help plugin_name    Print plugin usage
  -V,--version             Print the microCI version
  -T,--test-config         Configuration test
  -A,--activity-diagram    Generate activity diagram
  -a,--append-log          Append log
  --ignore-cache           Force update of docker images, bypassing the pull cache
  --latest                 Print the latest microCI release tag from GitHub
  --log-level LEVEL        Set log level: trace, debug, info (default), warn, error, critical or off
  -s,--skip-plugin a,b     Temporarily skip execution of the listed plugins (comma-separated)
  -O,--only name           Execute only a single step
  -l,--list                List steps
  -N,--number N[,N...]     Execute one or more numbered steps
  -x,--hash hh             Execute the hh step
  -U,--update-db           Update observability database
  -u,--update              Update microCI to stable stream
  -D,--update-dev          Update microCI to development stream
  -X,--uninstall           Uninstall
  -S,--stop                Stop docker containers
  --editor                 Start the embedded web editor at http://127.0.0.1:10000
  -i,--input file.yml      Load the configuration from file.yml
  -H,--home alt_home_dir   Alternative home directory
  -c,--config gitlab_ci    Create a .gitlab-ci.yml example config
  -n,--new                 Print commands to create step
  -n,--new asciidoc        Create a documentation step
  -n,--new bash            Create a command line step
  -n,--new beamer          Create a PDF presentation step
  -n,--new clang-format    Create a code format step
  -n,--new clang-tidy      Create a C++ SAST step
  -n,--new cppcheck        Create a C++ SAST step
  -n,--new cpp             Create a C++ command line build step
  -n,--new docker_build    Create a local docker build step
  -n,--new docmd           Create a documentation step
  -n,--new doxygen         Create a documentation step
  -n,--new fetch           Create a download external artfact step
  -n,--new flawfinder      Create a C++ SAST step
  -n,--new git_deploy      Create a production deploy step
  -n,--new git_publish     Create a publish step
  -n,--new golang          Create a Golang build step
  -n,--new nodejs          Create a Node.js build step
  -n,--new jfrog           Create a upload/download artifact step
  -n,--new mermaid         Create a diagram generation step
  -n,--new minio           Create a upload/download artifact step
  -n,--new mkdocs_material Create a documentation step
  -n,--new pandoc          Create a document conversion step
  -n,--new pikchr          Create a diagram generation step
  -n,--new plantuml        Create a diagram generation step
  -n,--new raspberry_pico  Create a embedded software build step - Raspberry Pico
  -n,--new sent            Create a presentation step
  -n,--new skip            Create a placeholder step
  -n,--new template        Create a template step
  -n,--new unsafe          Create a command line step in host
  -n,--new vhdl-format     Create a code format step

)";

  std::string externalHelp(reinterpret_cast<const char *>(external_help_txt), external_help_txt_len);
  return mainHelp + externalHelp;
}

struct TemplateFile {
  std::string fileName;
  unsigned char *fileContent;
  unsigned int fileSize;
  bool appendIfExists;
};

using TemplateType = std::string;

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void mergeTemplateToFile(const std::string &yamlFileName, [[maybe_unused]] const TemplateType &type,
                         const TemplateFile &tpl) {
  auto fileName = tpl.fileName;
  // Caso seja utilizado algum path diferente do default
  if (fileName == ".microCI.yml") {
    fileName = yamlFileName;
  }

  auto folderPos = fileName.find_last_of("/");
  if (folderPos != std::string::npos) {
    auto folderName = fileName.substr(0, folderPos);
    debugConsoleBox({std::format("Creating folder '{}'", folderName)});
    std::filesystem::create_directories(folderName);
  }

  if (!tpl.appendIfExists and std::filesystem::exists(fileName)) {
    debugConsoleBox({std::format("File '{}' already exists", fileName)});
    return;
  } else if (tpl.appendIfExists and std::filesystem::exists(fileName)) {
    debugConsoleBox({std::format("The file '{}' was edited from the template", fileName)});
    std::string step{reinterpret_cast<char *>(tpl.fileContent), tpl.fileSize};
    step.erase(0, step.find("steps:") + 7);
    std::ofstream out(fileName, std::ios_base::app);
    out << "\n# --- PLEASE MERGE THE CONTENT BELOW TO YOUR RECIPE ---\n";
    out << step;
  } else {
    debugConsoleBox({std::format("The file '{}' was created from the template", fileName)});
    std::ofstream out(fileName);
    out.write(reinterpret_cast<char *>(tpl.fileContent), tpl.fileSize);
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void loadMicroCIEnvironmentVariables(MicroCI &uCI, char **envp) {
  // Load environment variables
  for (char **env = envp; *env != nullptr; env++) {
    auto envStr = std::string{*env};
    if (envStr.size() > 7 and envStr.substr(0, 8) == "MICROCI_") {
      auto pos = envStr.find_first_of("=");
      EnvironmentVariable environmentVariable;
      environmentVariable.name  = envStr.substr(0, pos);
      environmentVariable.value = envStr.substr(pos + 1);
      uCI.SetEnvironmentVariable(environmentVariable);
    }
  }
}

// ----------------------------------------------------------------------
// See https://docs.gitlab.com/ee/ci/variables/predefined_variables.html
// ----------------------------------------------------------------------
void loadGitlabEnvironmentVariables(MicroCI &uCI, char **envp) {
  std::set<std::string> allowedEnvironmentVariables = {
      "CHAT_CHANNEL",          // Pipeline	The Source chat channel that triggered the ChatOps command.
      "CHAT_INPUT",            // Pipeline	The additional arguments passed with the ChatOps command.
      "CHAT_USER_ID",          // Pipeline	The chat service’s user ID of the user who triggered the ChatOps command.
      "CI",                    // Pipeline	Available for all jobs executed in CI/CD. true when available.
      "CI_API_V4_URL",         // Pipeline	The GitLab API v4 root URL.
      "CI_API_GRAPHQL_URL",    // Pipeline	The GitLab API GraphQL root URL. Introduced in GitLab 15.11.
      "CI_BUILDS_DIR",         // Job-only	The top-level directory where builds are executed.
      "CI_COMMIT_AUTHOR",      // Pre-pipeline	The author of the commit in Name <email> format.
      "CI_COMMIT_BEFORE_SHA",  // Pre-pipeline	The previous latest commit present on a branch or tag. Is always
                               // 0000000000000000000000000000000000000000 for merge request pipelines, the first commit
                               // in pipelines for branches or tags, or when manually running a pipeline.
      "CI_COMMIT_BRANCH",  // Pre-pipeline	The commit branch name. Available in branch pipelines, including pipelines
                           // for the default branch. Not available in merge request pipelines or tag pipelines.
      "CI_COMMIT_DESCRIPTION",    // Pre-pipeline	The description of the commit. If the title is shorter than 100
                                  // characters, the message without the first line.
      "CI_COMMIT_MESSAGE",        // Pre-pipeline	The full commit message.
      "CI_COMMIT_REF_NAME",       // Pre-pipeline	The branch or tag name for which project is built.
      "CI_COMMIT_REF_PROTECTED",  // Pre-pipeline	true if the job is running for a protected reference, false otherwise.
      "CI_COMMIT_REF_SLUG",       // Pre-pipeline	CI_COMMIT_REF_NAME in lowercase, shortened to 63 bytes, and with
                             // everything except 0-9 and a-z replaced with -. No leading / trailing -. Use in URLs,
                             // host names and domain names.
      "CI_COMMIT_SHA",          // Pre-pipeline	The commit revision the project is built for.
      "CI_COMMIT_SHORT_SHA",    // Pre-pipeline	The first eight characters of CI_COMMIT_SHA.
      "CI_COMMIT_TAG",          // Pre-pipeline	The commit tag name. Available only in pipelines for tags.
      "CI_COMMIT_TAG_MESSAGE",  // Pre-pipeline	The commit tag message. Available only in pipelines for tags. Introduced
                                // in GitLab 15.5.
      "CI_COMMIT_TIMESTAMP",    // Pre-pipeline	The timestamp of the commit in the ISO 8601 format. For example,
                                // 2022-01-31T16:47:55Z. UTC by default.
      "CI_COMMIT_TITLE",        // Pre-pipeline	The title of the commit. The full first line of the message.
      "CI_CONCURRENT_ID",       // Job-only	The unique ID of build execution in a single executor.
      "CI_CONCURRENT_PROJECT_ID",  // Job-only	The unique ID of build execution in a single executor and project.
      "CI_CONFIG_PATH",            // Pipeline	The path to the CI/CD configuration file. Defaults to .gitlab-ci.yml.
      "CI_DEBUG_TRACE",            // Pipeline	true if debug logging (tracing) is enabled.
      "CI_DEBUG_SERVICES",         // Pipeline	true if service container logging is enabled. Introduced in GitLab 15.7.
                                   // Requires GitLab Runner 15.7.
      "CI_DEFAULT_BRANCH",         // Pipeline	The name of the project’s default branch.
      "CI_DEPENDENCY_PROXY_DIRECT_GROUP_IMAGE_PREFIX",  // Pipeline	The direct group image prefix for pulling images
                                                        // through the Dependency Proxy.
      "CI_DEPENDENCY_PROXY_GROUP_IMAGE_PREFIX",         // Pipeline	The top-level group image prefix for pulling images
                                                        // through the Dependency Proxy.
      "CI_DEPENDENCY_PROXY_PASSWORD",  // Pipeline	The password to pull images through the Dependency Proxy.
      "CI_DEPENDENCY_PROXY_SERVER",    // Pipeline	The server for logging in to the Dependency Proxy. This variable is
                                       // equivalent to $CI_SERVER_HOST:$CI_SERVER_PORT.
      "CI_DEPENDENCY_PROXY_USER",      // Pipeline	The username to pull images through the Dependency Proxy.
      "CI_DEPLOY_FREEZE",  // Pre-pipeline	Only available if the pipeline runs during a deploy freeze window. true when
                           // available.
      "CI_DEPLOY_PASSWORD",  // Job-only	The authentication password of the GitLab Deploy Token, if the project has
                             // one.
      "CI_DEPLOY_USER",      // Job-only	The authentication username of the GitLab Deploy Token, if the project has one.
      "CI_DISPOSABLE_ENVIRONMENT",  // Pipeline	Only available if the job is executed in a disposable environment
                                    // (something that is created only for this job and disposed of/destroyed after the
                                    // execution - all executors except shell and ssh). true when available.
      "CI_ENVIRONMENT_NAME",  // Pipeline	The name of the environment for this job. Available if environment:name is
                              // set.
      "CI_ENVIRONMENT_SLUG",  // Pipeline	The simplified version of the environment name, suitable for inclusion in DNS,
                              // URLs, Kubernetes labels, and so on. Available if environment:name is set. The slug is
                              // truncated to 24 characters. A random suffix is automatically added to uppercase
                              // environment names.
      "CI_ENVIRONMENT_URL",   // Pipeline	The URL of the environment for this job. Available if environment:url is set.
      "CI_ENVIRONMENT_ACTION",  // Pipeline	The action annotation specified for this job’s environment. Available if
                                // environment:action is set. Can be start, prepare, or stop.
      "CI_ENVIRONMENT_TIER",    // Pipeline	The deployment tier of the environment for this job.
      "CI_GITLAB_FIPS_MODE",    // Pre-pipeline	Only available if FIPS mode is enabled in the GitLab instance. true when
                                // available.
      "CI_HAS_OPEN_REQUIREMENTS",  // Pipeline	Only available if the pipeline’s project has an open requirement. true
                                   // when available.
      "CI_JOB_ID",                // Job-only	The internal ID of the job, unique across all jobs in the GitLab instance.
      "CI_JOB_IMAGE",             // Pipeline	The name of the Docker image running the job.
      "CI_JOB_JWT (Deprecated)",  // Pipeline	A RS256 JSON web token to authenticate with third party systems that
                                  // support JWT authentication, for example HashiCorp’s Vault. Deprecated in
                                  // GitLab 15.9 and scheduled to be removed in GitLab 17.0. Use ID tokens instead.
      "CI_JOB_JWT_V1 (Deprecated)",  // Pipeline	The same value as CI_JOB_JWT. Deprecated in GitLab 15.9 and scheduled
                                     // to be removed in GitLab 17.0. Use ID tokens instead.
      "CI_JOB_JWT_V2 (Deprecated)",  // Pipeline	A newly formatted RS256 JSON web token to increase compatibility.
                                     // Similar to CI_JOB_JWT, except the issuer (iss) claim is changed from gitlab.com
                                     // to https://gitlab.com, sub has changed from job_id to a string that contains the
                                     // project path, and an aud claim is added. The aud field is a constant value.
                                     // Trusting JWTs in multiple relying parties can lead to one RP sending a JWT to
                                     // another one and acting maliciously as a job. Deprecated in GitLab 15.9 and
                                     // scheduled to be removed in GitLab 17.0. Use ID tokens instead.
      "CI_JOB_MANUAL",               // Pipeline	Only available if the job was started manually. true when available.
      "CI_JOB_NAME",                 // Pipeline	The name of the job.
      "CI_JOB_NAME_SLUG",  // Pipeline	CI_JOB_NAME in lowercase, shortened to 63 bytes, and with everything except 0-9
                           // and a-z replaced with -. No leading / trailing -. Use in paths. Introduced in GitLab 15.4.
      "CI_JOB_STAGE",      // Pipeline	The name of the job’s stage.
      "CI_JOB_STATUS",   // Job-only	The status of the job as each runner stage is executed. Use with after_script. Can
                         // be success, failed, or canceled.
      "CI_JOB_TIMEOUT",  // Job-only	The job timeout, in seconds. Introduced in GitLab 15.7. Requires GitLab
                         // Runner 15.7.
      "CI_JOB_TOKEN",    // Job-only	A token to authenticate with certain API endpoints. The token is valid as long as
                         // the job is running.
      "CI_JOB_URL",      // Job-only	The job details URL.
      "CI_JOB_STARTED_AT",     // Job-only	The date and time when a job started, in ISO 8601 format. For example,
                               // 2022-01-31T16:47:55Z. UTC by default.
      "CI_KUBERNETES_ACTIVE",  // Pre-pipeline	Only available if the pipeline has a Kubernetes cluster available for
                               // deployments. true when available.
      "CI_NODE_INDEX",         // Pipeline	The index of the job in the job set. Only available if the job uses parallel.
      "CI_NODE_TOTAL",  // Pipeline	The total number of instances of this job running in parallel. Set to 1 if the job
                        // does not use parallel.
      "CI_OPEN_MERGE_REQUESTS",  // Pre-pipeline	A comma-separated list of up to four merge requests that use the
                                 // current branch and project as the merge request source. Only available in branch and
                                 // merge request pipelines if the branch has an associated merge request. For example,
                                 // gitlab-org/gitlab!333,gitlab-org/gitlab-foss!11.
      "CI_PAGES_DOMAIN",         // Pipeline	The configured domain that hosts GitLab Pages.
      "CI_PAGES_URL",            // Pipeline	The URL for a GitLab Pages site. Always a subdomain of CI_PAGES_DOMAIN.
      "CI_PIPELINE_ID",          // Job-only	The instance-level ID of the current pipeline. This ID is unique across all
                                 // projects on the GitLab instance.
      "CI_PIPELINE_IID",     // Pipeline	The project-level IID (internal ID) of the current pipeline. This ID is unique
                             // only in the current project.
      "CI_PIPELINE_SOURCE",  // Pre-pipeline	How the pipeline was triggered. The value can be one of the pipeline
                             // sources.
      "CI_PIPELINE_TRIGGERED",   // Pipeline	true if the job was triggered.
      "CI_PIPELINE_URL",         // Job-only	The URL for the pipeline details.
      "CI_PIPELINE_CREATED_AT",  // Pre-pipeline	The date and time when the pipeline was created, in ISO 8601 format.
                                 // For example, 2022-01-31T16:47:55Z. UTC by default.
      "CI_PIPELINE_NAME",        // Pre-pipeline	The pipeline name defined in workflow:name. Introduced in GitLab 16.3.
      "CI_PROJECT_DIR",   // Job-only	The full path the repository is cloned to, and where the job runs from. If the
                          // GitLab Runner builds_dir parameter is set, this variable is set relative to the value of
                          // builds_dir. For more information, see the Advanced GitLab Runner configuration.
      "CI_PROJECT_ID",    // Pipeline	The ID of the current project. This ID is unique across all projects on the GitLab
                          // instance.
      "CI_PROJECT_NAME",  // Pipeline	The name of the directory for the project. For example if the project URL is
                          // gitlab.example.com/group-name/project-1, CI_PROJECT_NAME is project-1.
      "CI_PROJECT_NAMESPACE",     // Pipeline	The project namespace (username or group name) of the job.
      "CI_PROJECT_NAMESPACE_ID",  // Pipeline	The project namespace ID of the job. Introduced in GitLab 15.7.
      "CI_PROJECT_PATH_SLUG",     // Pipeline	$CI_PROJECT_PATH in lowercase with characters that are not a-z or 0-9
                                  // replaced with - and shortened to 63 bytes. Use in URLs and domain names.
      "CI_PROJECT_PATH",          // Pipeline	The project namespace with the project name included.
      "CI_PROJECT_REPOSITORY_LANGUAGES",  // Pipeline	A comma-separated, lowercase list of the languages used in the
                                          // repository. For example ruby,javascript,html,css. The maximum number of
                                          // languages is limited to 5. An issue proposes to increase the limit.
      "CI_PROJECT_ROOT_NAMESPACE",  // Pipeline	The root project namespace (username or group name) of the job. For
                                    // example, if CI_PROJECT_NAMESPACE is root-group/child-group/grandchild-group,
                                    // CI_PROJECT_ROOT_NAMESPACE is root-group.
      "CI_PROJECT_TITLE",        // Pipeline	The human-readable project name as displayed in the GitLab web interface.
      "CI_PROJECT_DESCRIPTION",  // Pipeline	The project description as displayed in the GitLab web interface.
                                 // Introduced in GitLab 15.1.
      "CI_PROJECT_URL",          // Pipeline	The HTTP(S) address of the project.
      "CI_PROJECT_VISIBILITY",   // Pipeline	The project visibility. Can be internal, private, or public.
      "CI_PROJECT_CLASSIFICATION_LABEL",  // Pipeline	The project external authorization classification label.
      "CI_REGISTRY",  // Pipeline	Address of the container registry server, formatted as <host>[:<port>]. For example:
                      // registry.gitlab.example.com. Only available if the container registry is enabled for the GitLab
                      // instance.
      "CI_REGISTRY_IMAGE",  // Pipeline	Base address for the container registry to push, pull, or tag project’s images,
                            // formatted as <host>[:<port>]/<project_full_path>. For example:
                            // registry.gitlab.example.com/my_group/my_project. Image names must follow the container
                            // registry naming convention. Only available if the container registry is enabled for the
                            // project.
      "CI_REGISTRY_PASSWORD",  // Job-only	The password to push containers to the GitLab project’s container registry.
                               // Only available if the container registry is enabled for the project. This password
                               // value is the same as the CI_JOB_TOKEN and is valid only as long as the job is running.
                               // Use the CI_DEPLOY_PASSWORD for long-lived access to the registry
      "CI_REGISTRY_USER",  // Job-only	The username to push containers to the project’s GitLab container registry. Only
                           // available if the container registry is enabled for the project.
      "CI_RELEASE_DESCRIPTION",  // Pipeline	The description of the release. Available only on pipelines for tags.
                                 // Description length is limited to first 1024 characters. Introduced in GitLab 15.5.
      "CI_REPOSITORY_URL",  // Job-only	The full path to Git clone (HTTP) the repository with a CI/CD job token, in the
                            // format https://gitlab-ci-token:$CI_JOB_TOKEN@gitlab.example.com/my-group/my-project.git.
      "CI_RUNNER_DESCRIPTION",      // Job-only	The description of the runner.
      "CI_RUNNER_EXECUTABLE_ARCH",  // Job-only	The OS/architecture of the GitLab Runner executable. Might not be the
                                    // same as the environment of the executor.
      "CI_RUNNER_ID",               // Job-only	The unique ID of the runner being used.
      "CI_RUNNER_REVISION",         // Job-only	The revision of the runner running the job.
      "CI_RUNNER_SHORT_TOKEN",      // Job-only	The runner’s unique ID, used to authenticate new job requests. The token
                                    // contains a prefix, and the first 17 characters are used.
      "CI_RUNNER_TAGS",             // Job-only	A comma-separated list of the runner tags.
      "CI_RUNNER_VERSION",          // Job-only	The version of the GitLab Runner running the job.
      "CI_SERVER_FQDN",             // Pipeline	The fully qualified domain name (FQDN) of the instance. For example
                                    // gitlab.example.com:8080. Introduced in GitLab 16.10.
      "CI_SERVER_HOST",  // Pipeline	The host of the GitLab instance URL, without protocol or port. For example
                         // gitlab.example.com.
      "CI_SERVER_NAME",  // Pipeline	The name of CI/CD server that coordinates jobs.
      "CI_SERVER_PORT",  // Pipeline	The port of the GitLab instance URL, without host or protocol. For example 8080.
      "CI_SERVER_PROTOCOL",  // Pipeline	The protocol of the GitLab instance URL, without host or port. For example
                             // https.
      "CI_SERVER_SHELL_SSH_HOST",  // Pipeline	The SSH host of the GitLab instance, used for access to Git repositories
                                   // through SSH. For example gitlab.com. Introduced in GitLab 15.11.
      "CI_SERVER_SHELL_SSH_PORT",  // Pipeline	The SSH port of the GitLab instance, used for access to Git repositories
                                   // through SSH. For example 22. Introduced in GitLab 15.11.
      "CI_SERVER_REVISION",        // Pipeline	GitLab revision that schedules jobs.
      "CI_SERVER_TLS_CA_FILE",     // Pipeline	File containing the TLS CA certificate to verify the GitLab server when
                                   // tls-ca-file set in runner settings.
      "CI_SERVER_TLS_CERT_FILE",   // Pipeline	File containing the TLS certificate to verify the GitLab server when
                                   // tls-cert-file set in runner settings.
      "CI_SERVER_TLS_KEY_FILE",    // Pipeline	File containing the TLS key to verify the GitLab server when tls-key-file
                                   // set in runner settings.
      "CI_SERVER_URL",  // Pipeline	The base URL of the GitLab instance, including protocol and port. For example
                        // https://gitlab.example.com:8080.
      "CI_SERVER_VERSION_MAJOR",    // Pipeline	The major version of the GitLab instance. For example, if the GitLab
                                    // version is 17.2.1, the CI_SERVER_VERSION_MAJOR is 17.
      "CI_SERVER_VERSION_MINOR",    // Pipeline	The minor version of the GitLab instance. For example, if the GitLab
                                    // version is 17.2.1, the CI_SERVER_VERSION_MINOR is 2.
      "CI_SERVER_VERSION_PATCH",    // Pipeline	The patch version of the GitLab instance. For example, if the GitLab
                                    // version is 17.2.1, the CI_SERVER_VERSION_PATCH is 1.
      "CI_SERVER_VERSION",          // Pipeline	The full version of the GitLab instance.
      "CI_SERVER",                  // Job-only	Available for all jobs executed in CI/CD. yes when available.
      "CI_SHARED_ENVIRONMENT",      // Pipeline	Only available if the job is executed in a shared environment (something
                                    // that is persisted across CI/CD invocations, like the shell or ssh executor). true
                                    // when available.
      "CI_TEMPLATE_REGISTRY_HOST",  // Pipeline	The host of the registry used by CI/CD templates. Defaults to
                                    // registry.gitlab.com. Introduced in GitLab 15.3.
      "CI_TRIGGER_SHORT_TOKEN",  // Job-only	First 4 characters of the trigger token of the current job. Only available
                                 // if the pipeline was triggered with a trigger token. For example, for a trigger token
                                 // of glptt-dbf556605bcad4d9db3ec5fcef84f78f9b4fec28, CI_TRIGGER_SHORT_TOKEN would be
                                 // dbf5. Introduced in GitLab 17.0.
      "GITLAB_CI",               // Pipeline	Available for all jobs executed in CI/CD. true when available.
      "GITLAB_FEATURES",    // Pipeline	The comma-separated list of licensed features available for the GitLab instance
                            // and license.
      "GITLAB_USER_EMAIL",  // Pipeline	The email of the user who started the pipeline, unless the job is a manual job.
                            // In manual jobs, the value is the email of the user who started the job.
      "GITLAB_USER_ID",     // Pipeline	The numeric ID of the user who started the pipeline, unless the job is a manual
                            // job. In manual jobs, the value is the ID of the user who started the job.
      "GITLAB_USER_LOGIN",  // Pipeline	The unique username of the user who started the pipeline, unless the job is a
                            // manual job. In manual jobs, the value is the username of the user who started the job.
      "GITLAB_USER_NAME",   // Pipeline	The display name (user-defined Full name in the profile settings) of the user
                           // who started the pipeline, unless the job is a manual job. In manual jobs, the value is the
                           // name of the user who started the job.
      "KUBECONFIG",  // Pipeline	The path to the kubeconfig file with contexts for every shared agent connection. Only
                     // available when a GitLab agent is authorized to access the project.
      "TRIGGER_PAYLOAD",  // Pipeline	The webhook payload. Only available when a pipeline is triggered with a webhook.
  };

  for (char **env = envp; *env != nullptr; env++) {
    auto envStr = std::string{*env};
    auto pos    = envStr.find_first_of("=");
    if (pos != std::string::npos) {
      EnvironmentVariable environmentVariable;
      environmentVariable.name  = envStr.substr(0, pos);
      environmentVariable.value = envStr.substr(pos + 1);
      if (allowedEnvironmentVariables.count(environmentVariable.name) == 1) {
        uCI.SetEnvironmentVariable(environmentVariable);
      }
    }
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void customTerminateHandler() {
  // Check if terminate was invoked due to an uncaught exception
  if (auto current_exc = std::current_exception()) {
    try {
      std::rethrow_exception(current_exc);
    } catch (const std::exception &e) {
      std::cout << "echo \"Uncaught exception: " << e.what() << "\"\n";
    } catch (...) {
      std::cout << "echo \"Uncaught unknown exception.\"\n";
    }
  }
  // Exiting program with custom error code.
  std::exit(1);
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto updateCmd() -> std::string {
  return R"(
echo "🚀 Updating to the latest stable release..."
set -euo pipefail
tmp=$(sudo mktemp /usr/bin/microCI.XXXXXX)
trap 'sudo rm -f "$tmp"' EXIT
if sudo curl -fsSL \
  https://github.com/geraldolsribeiro/microci/releases/latest/download/microCI \
  --retry 3 --connect-timeout 15 --max-time 300 \
  -o "$tmp" && sudo test -s "$tmp" && sudo chmod 755 "$tmp" && sudo mv -f "$tmp" /usr/bin/microCI; then
  trap - EXIT
  microCI --version
else
  echo "❌ Update failed; the existing microCI binary was preserved." >&2
  exit 1
fi
)";
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
// Print the tag of the latest stable release on GitHub (#58), using the same
// API endpoint that sh/MicroCI.sh uses to locate the latest binary.
// Returns an empty string when the release cannot be fetched.
auto latestReleaseTag() -> std::string {
  constexpr auto apiUrl = "https://api.github.com/repos/geraldolsribeiro/microCI/releases/latest";
  std::string body{};
  char buffer[4096]{};
  auto *pipe =
      popen(("curl -fsSL --retry 3 --connect-timeout 15 --max-time 60 " + std::string(apiUrl)).c_str(), "r");
  if (pipe == nullptr) {
    return {};
  }
  while (std::fgets(buffer, sizeof(buffer), pipe) != nullptr) {
    body.append(buffer);
  }
  const auto status = pclose(pipe);
  if (status != 0 or body.empty()) {
    return {};
  }
  try {
    const auto json = nlohmann::json::parse(body);
    return json.value("tag_name", std::string{});
  } catch (const nlohmann::json::exception &) {
    return {};
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto updateDevCmd() -> std::string {
  return R"(
echo "🚧 Updating to the development stream..."
set -euo pipefail
tmp=$(sudo mktemp /usr/bin/microCI.XXXXXX)
trap 'sudo rm -f "$tmp"' EXIT
if sudo curl -fsSL \
  https://github.com/geraldolsribeiro/microci/releases/download/latest/microCI \
  --retry 3 --connect-timeout 15 --max-time 300 \
  -o "$tmp" && sudo test -s "$tmp" && sudo chmod 755 "$tmp" && sudo mv -f "$tmp" /usr/bin/microCI; then
  trap - EXIT
  microCI --version
else
  echo "❌ Update failed; the existing microCI binary was preserved." >&2
  exit 1
fi
)";
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto uninstallCmd() -> std::string {
  return R"(
echo "🔥 Removing microCI..."
sudo rm -f /usr/bin/microCI
)";
}

// ----------------------------------------------------------------------
// microci-editor API v1 helpers. Contract reference: the microci-editor
// repository, docs/microci-integration.md and dev/server/main.cpp (the same
// cpp-httplib version vendored under include/3rd/).
// ----------------------------------------------------------------------
namespace {

// FNV-1a 64-bit hash of the content bytes. Deriving the revision from the
// content makes external edits (another editor, or `microCI` itself) change
// the revision, so the next editor save collides with 412 without bookkeeping.
auto contentRevision(const std::string &content) -> std::string {
  constexpr uint64_t fnvOffsetBasis = 14695981039346656037ULL;
  constexpr uint64_t fnvPrime = 1099511628211ULL;
  uint64_t hash = fnvOffsetBasis;
  for (const unsigned char c : content) {
    hash ^= c;
    hash *= fnvPrime;
  }
  char hex[17];
  std::snprintf(hex, sizeof(hex), "%016llx", static_cast<unsigned long long>(hash));
  return std::string("W/\"") + hex + "\"";
}

auto readFile(const std::string &path, std::string &out) -> bool {
  std::ifstream in(path, std::ios::binary);
  if (not in) {
    return false;
  }
  std::ostringstream buffer;
  buffer << in.rdbuf();
  out = buffer.str();
  return true;
}

auto writeFile(const std::string &path, const std::string &content) -> bool {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (not out) {
    return false;
  }
  out.write(content.data(), static_cast<std::streamsize>(content.size()));
  return static_cast<bool>(out);
}

// Atomic save: write to <path>.tmp then rename over the target.
auto writeFileAtomic(const std::string &path, const std::string &content) -> bool {
  if (not writeFile(path + ".tmp", content)) {
    return false;
  }
  return std::rename((path + ".tmp").c_str(), path.c_str()) == 0;
}

auto nowIso8601() -> std::string {
  const auto now = std::chrono::system_clock::now();
  const std::time_t t = std::chrono::system_clock::to_time_t(now);
  std::tm utc{};
#ifdef _WIN32
  gmtime_s(&utc, &t);
#else
  ::gmtime_r(&t, &utc);
#endif
  char buffer[32];
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", &utc);
  return buffer;
}

// Random 128-bit hex session token, one per server run.
auto randomTokenHex() -> std::string {
  unsigned char bytes[16];
  std::ifstream urandom("/dev/urandom", std::ios::binary);
  if (urandom.read(reinterpret_cast<char *>(bytes), sizeof(bytes))) {
    std::ostringstream hex;
    hex << std::hex;
    for (const unsigned char b : bytes) {
      hex.width(2), hex.fill('0'), hex << static_cast<int>(b);
    }
    return hex.str();
  }
  // Fallback (Windows builds have no /dev/urandom): mix in the clock. The
  // loopback bind is the security boundary, same as the token gate.
  const auto seed =
      static_cast<unsigned long>(std::chrono::steady_clock::now().time_since_epoch().count());
  std::ostringstream hex;
  hex << std::hex << seed;
  return hex.str();
}

// Escape a string as a JSON string value (without the surrounding quotes).
auto jsonEscape(const std::string &raw) -> std::string {
  std::string out;
  out.reserve(raw.size() + 8);
  for (const unsigned char c : raw) {
    switch (c) {
    case '"':
      out += "\\\"";
      break;
    case '\\':
      out += "\\\\";
      break;
    case '\b':
      out += "\\b";
      break;
    case '\f':
      out += "\\f";
      break;
    case '\n':
      out += "\\n";
      break;
    case '\r':
      out += "\\r";
      break;
    case '\t':
      out += "\\t";
      break;
    default:
      if (c < 0x20) {
        char buffer[8];
        std::snprintf(buffer, sizeof(buffer), "\\u%04x", c);
        out += buffer;
      } else {
        out += static_cast<char>(c);
      }
    }
  }
  return out;
}

auto jsonQuote(const std::string &raw) -> std::string { return "\"" + jsonEscape(raw) + "\""; }

auto appendUtf8(std::string &out, uint32_t codePoint) -> void {
  if (codePoint < 0x80) {
    out += static_cast<char>(codePoint);
  } else if (codePoint < 0x800) {
    out += static_cast<char>(0xC0 | (codePoint >> 6));
    out += static_cast<char>(0x80 | (codePoint & 0x3F));
  } else if (codePoint < 0x10000) {
    out += static_cast<char>(0xE0 | (codePoint >> 12));
    out += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
    out += static_cast<char>(0x80 | (codePoint & 0x3F));
  } else {
    out += static_cast<char>(0xF0 | (codePoint >> 18));
    out += static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F));
    out += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
    out += static_cast<char>(0x80 | (codePoint & 0x3F));
  }
}

auto hexDigitValue(char c) -> int {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}

auto parseHex4(const std::string &s, size_t at, uint32_t &out) -> bool {
  if (at + 4 > s.size()) {
    return false;
  }
  uint32_t value = 0;
  for (size_t i = 0; i < 4; ++i) {
    const int digit = hexDigitValue(s[at + i]);
    if (digit < 0)
      return false;
    value = value * 16 + static_cast<uint32_t>(digit);
  }
  out = value;
  return true;
}

// Minimal JSON object reader: extracts the string value of a top-level key.
// Enough for {"source": "..."} request bodies — no general parser needed.
auto extractJsonString(const std::string &body, const std::string &key, std::string &out) -> bool {
  const std::string needle = "\"" + key + "\"";
  size_t pos = body.find(needle);
  if (pos == std::string::npos)
    return false;
  pos = body.find(':', pos + needle.size());
  if (pos == std::string::npos)
    return false;
  ++pos;
  while (pos < body.size() && std::isspace(static_cast<unsigned char>(body[pos])))
    ++pos;
  if (pos >= body.size() || body[pos] != '"')
    return false;
  ++pos;

  std::string result;
  while (pos < body.size()) {
    const char c = body[pos++];
    if (c == '"') {
      out = result;
      return true;
    }
    if (c != '\\') {
      result += c;
      continue;
    }
    if (pos >= body.size())
      return false;
    const char escape = body[pos++];
    switch (escape) {
    case '"':
      result += '"';
      break;
    case '\\':
      result += '\\';
      break;
    case '/':
      result += '/';
      break;
    case 'b':
      result += '\b';
      break;
    case 'f':
      result += '\f';
      break;
    case 'n':
      result += '\n';
      break;
    case 'r':
      result += '\r';
      break;
    case 't':
      result += '\t';
      break;
    case 'u': {
      uint32_t codePoint = 0;
      if (!parseHex4(body, pos, codePoint))
        return false;
      pos += 4;
      // Combine surrogate pairs into a single code point.
      if (codePoint >= 0xD800 && codePoint <= 0xDBFF && pos + 6 <= body.size() &&
          body[pos] == '\\' && body[pos + 1] == 'u') {
        uint32_t low = 0;
        if (parseHex4(body, pos + 2, low) && low >= 0xDC00 && low <= 0xDFFF) {
          codePoint = 0x10000 + ((codePoint - 0xD800) << 10) + (low - 0xDC00);
          pos += 6;
        }
      }
      appendUtf8(result, codePoint);
      break;
    }
    default:
      return false;
    }
  }
  return false;
}

constexpr const char *jsonContentType = "application/json; charset=utf-8";

auto sendJson(httplib::Response &response, int status, const std::string &body) -> void {
  response.status = status;
  response.set_content(body, jsonContentType);
}

auto sendJsonError(httplib::Response &response, int status, const std::string &code,
                   const std::string &message, const std::string &details = {}) -> void {
  std::string body{"{\"error\":{\"code\":\"" + jsonEscape(code) + "\",\"message\":\"" +
                   jsonEscape(message) + "\""};
  if (not details.empty()) {
    body += ",\"details\":" + details;
  }
  body += "}}";
  sendJson(response, status, body);
}

// One-line script setting the bootstrap fragment when the URL has none, so
// any plain visit boots the editor in embedded mode (the editor scrubs the
// token from the address bar immediately).
auto injectEditorBootstrap(const std::string &html, const std::string &token) -> std::string {
  const std::string script =
      "<script>if(!location.hash)location.hash=\"mode=embedded&token=" + token + "\";</script>";
  const size_t headClose = html.find("</head>");
  if (headClose == std::string::npos) {
    return script + html;
  }
  return html.substr(0, headClose) + script + html.substr(headClose);
}

struct EmbeddedEditorSession {
  std::string token;
  std::string configPath;  // configuration file, resolved to an absolute path
  std::string filename;    // basename of the configuration file
  std::string html;        // editor HTML with the bootstrap script injected
  std::mutex mutex;        // serializes file read-modify-write cycles
};

}  // namespace

// ----------------------------------------------------------------------
// Serve the embedded microci-editor web UI (https://github.com/
// geraldolsribeiro/microci-editor) on localhost until Ctrl-C. The editor
// boots in embedded mode and loads/saves the configuration file through the
// API v1 contract (session, config GET/PUT with optimistic concurrency and
// validate), guarded by a per-run session token.
// ----------------------------------------------------------------------
auto startEmbeddedEditor(const std::string &configFileName) -> int {
  constexpr auto host = "127.0.0.1";
  constexpr auto port = 10000;

  static auto svr = httplib::Server{};
  std::signal(SIGINT, [](int) { svr.stop(); });
  std::signal(SIGTERM, [](int) { svr.stop(); });

  EmbeddedEditorSession session{};
  // Same rule as normal runs: a missing input file is a hard error, so the
  // editor never starts against a file it cannot load or save.
  if (not std::filesystem::exists(std::filesystem::absolute(configFileName))) {
    criticalErrorConsoleBox({std::format("The input file '{}' was not found", configFileName)});
    return 1;
  }
  session.token = randomTokenHex();
  session.configPath = std::filesystem::absolute(configFileName).string();
  session.filename = std::filesystem::path(configFileName).filename().string();
  {
    const std::string editorPage{reinterpret_cast<const char *>(___editor_index_html),
                                 ___editor_index_html_len};
    session.html = injectEditorBootstrap(editorPage, session.token);
  }

  const auto serveEditor =
      [&session](const httplib::Request & /*request*/, httplib::Response &response) {
        response.set_content(session.html, "text/html; charset=utf-8");
      };
  const auto stopEditor = [](const httplib::Request & /*request*/, httplib::Response &response) {
    response.set_content("<h1>microCI Editor</h1><p>Goodbye!</p>", "text/html; charset=utf-8");
    // Give the browser time to receive the goodbye page before closing
    // the listening socket and tearing the server down.
    std::thread([] {
      std::this_thread::sleep_for(std::chrono::milliseconds(200));
      svr.stop();
    }).detach();
  };

  // GET /api/v1/config — serve the file as it is on disk right now.
  const auto handleGetConfig =
      [&session](const httplib::Request & /*request*/, httplib::Response &response) {
        std::lock_guard<std::mutex> lock(session.mutex);
        std::string source;
        if (not readFile(session.configPath, source)) {
          sendJsonError(response, 500, "unavailable", "Could not read the configuration file.");
          return;
        }
        const std::string revision = contentRevision(source);
        std::string body{"{\"filename\":" + jsonQuote(session.filename) + ",\"path\":" +
                         jsonQuote(session.configPath) + ",\"source\":" + jsonQuote(source) +
                         ",\"revision\":" + jsonQuote(revision) + "}"};
        response.set_header("ETag", revision);
        sendJson(response, 200, body);
      };

  // PUT /api/v1/config — optimistic-concurrency save back to the same file.
  const auto handlePutConfig =
      [&session](const httplib::Request &request, httplib::Response &response) {
        const std::string ifMatch = request.get_header_value("If-Match");
        if (ifMatch.empty() || ifMatch == "*") {
          sendJsonError(response, 428, "precondition_required",
                        "Saves must send If-Match with the last known revision.");
          return;
        }

        std::string submitted;
        if (not extractJsonString(request.body, "source", submitted)) {
          sendJsonError(response, 422, "invalid_source",
                        "The request body must include a source string.");
          return;
        }

        std::lock_guard<std::mutex> lock(session.mutex);
        std::string current;
        if (not readFile(session.configPath, current)) {
          sendJsonError(response, 500, "unavailable", "Could not read the configuration file.");
          return;
        }
        const std::string currentRevision = contentRevision(current);
        if (ifMatch != currentRevision) {
          const std::string details = "{\"serverRevision\":" + jsonQuote(currentRevision) +
                                      ",\"serverSource\":" + jsonQuote(current) + "}";
          sendJsonError(response, 412, "revision_conflict",
                        "The configuration changed on the server.", details);
          return;
        }

        const bool unchanged = submitted == current;
        if (not unchanged) {
          // Keep the previous content as a backup, then swap atomically.
          writeFile(session.configPath + ".bak", current);
          if (not writeFileAtomic(session.configPath, submitted)) {
            sendJsonError(response, 500, "unavailable", "Could not write the configuration file.");
            return;
          }
        }
        const std::string revision = contentRevision(submitted);
        std::string body{"{\"revision\":" + jsonQuote(revision) + "," +
                         (unchanged ? "" : "\"backup\":" + jsonQuote(session.configPath + ".bak") +
                                               ",") +
                         "\"savedAt\":" + jsonQuote(nowIso8601()) + ",\"unchanged\":" +
                         (unchanged ? "true" : "false") + "}"};
        response.set_header("ETag", revision);
        sendJson(response, 200, body);
      };

  // Every /api/v1 request must carry the session token; unknown routes get
  // the structured 404 error body.
  const auto handleApi =
      [&session, &handleGetConfig, &handlePutConfig](const httplib::Request &request,
                                                     httplib::Response &response) {
        if (request.get_header_value("X-microCI-Token") != session.token) {
          sendJsonError(response, 401, "unauthorized", "Missing or invalid session token.");
          return;
        }
        const std::string &method = request.method;
        const std::string &target = request.path;

        if (method == "GET" && target == "/api/v1/session") {
          std::string body{"{\"user\":{\"name\":\"microci\"},\"capabilities\":{\"canSave\":true,"
                           "\"canValidate\":true,\"readOnly\":false}}"};
          sendJson(response, 200, body);
          return;
        }
        if (method == "GET" && target == "/api/v1/config") {
          handleGetConfig(request, response);
          return;
        }
        if (method == "PUT" && target == "/api/v1/config") {
          handlePutConfig(request, response);
          return;
        }
        if (method == "POST" && target == "/api/v1/validate") {
          // The editor validates the pipeline client side (schema + syntax),
          // so the host stays permissive.
          sendJson(response, 200, "{\"ok\":true,\"errors\":[],\"warnings\":[]}");
          return;
        }
        sendJsonError(response, 404, "not_found", "No route for " + method + " " + target + ".");
      };

  svr.Get("/", serveEditor);
  svr.Get("/index.html", serveEditor);
  svr.Get("/stop", stopEditor);
  svr.Get(R"(/api/v1/.*)", handleApi);
  svr.Put(R"(/api/v1/.*)", handleApi);
  svr.Post(R"(/api/v1/.*)", handleApi);

  infoConsoleBox({std::format("microci-editor at http://{}:{}", host, port),
                  std::format("Editing {}", std::filesystem::absolute(configFileName).string()),
                  "Press Ctrl-C to stop"});
  std::cout << std::flush;
  if (not svr.listen(host, port)) {
    criticalErrorConsoleBox({std::format("Unable to start the editor server at {}:{} (is the port in use?)", host, port)});
    return 1;
  }
  return 0;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto main([[maybe_unused]] int argc, char **argv, char **envp) -> int {
  //{{{

  std::set_terminate(customTerminateHandler);

  try {
    argh::parser cmdl(argv, argh::parser::Mode::PREFER_PARAM_FOR_UNREG_OPTION);

    auto validOptions = commandLineValidOptions();
    for (const auto &flag : cmdl.flags()) {
      const auto it =
          std::find_if(validOptions.begin(), validOptions.end(), [&](const auto &opt) { return opt == flag; });
      if (it == validOptions.end()) {
        criticalErrorConsoleBox({std::format("Invalid command line option: -{}", flag)});
        return 1;
      }
    }

    for (const auto &param : cmdl.params()) {
      const auto it =
          std::find_if(validOptions.begin(), validOptions.end(), [&](const auto &opt) { return opt == param.first; });
      if (it == validOptions.end()) {
        criticalErrorConsoleBox({std::format("Invalid command line option: -{} {}", param.first, param.second)});
        return 1;
      }
    }

    // Log level: the command line takes precedence over the MICROCI_LOG_LEVEL environment variable.
    auto logLevel = std::string{};
    cmdl({"--log-level"}) >> logLevel;
    if (logLevel.empty()) {
      if (const auto *envLogLevel = std::getenv("MICROCI_LOG_LEVEL")) {
        logLevel = envLogLevel;
      }
    }
    if (!logLevel.empty() and not setConsoleLogLevel(logLevel)) {
      criticalErrorConsoleBox({std::format("Invalid log level: '{}'", logLevel),
                               "Valid levels: trace, debug, info, warn, error, critical, off"});
      return 1;
    }

    if (cmdl[{"-u", "--update"}]) {
      std::cout << updateCmd() << std::endl;
      return 0;
    }
    if (cmdl[{"-D", "--update-dev"}]) {
      std::cout << updateDevCmd() << std::endl;
      return 0;
    }
    if (cmdl[{"-X", "--uninstall"}]) {
      std::cout << uninstallCmd();
      return 0;
    }
    if (cmdl[{"-S", "--stop"}]) {
      std::cout << "docker ps -q --filter 'name=^microci_' | xargs --no-run-if-empty docker stop" << std::endl;
      return 0;
    }
    if (cmdl[{"-V", "--version"}]) {
      std::cout << microci::version() << std::endl;
      return 0;
    }
    if (cmdl["--latest"]) {
      const auto latestTag = latestReleaseTag();
      if (latestTag.empty()) {
        criticalErrorConsoleBox({"Unable to fetch the latest release tag from GitHub."});
        return 1;
      }
      std::cout << latestTag << std::endl;
      return 0;
    }

    MicroCI uCI{};

    uCI.SetAppendLog(cmdl[{"-a", "--append-log"}]);
    uCI.SetIgnoreDockerImageCache(cmdl[{"--ignore-cache"}]);

    // clang-format off
    uCI.RegisterPlugin("skip",            std::make_shared<SkipPluginStepParser>(&uCI));
    uCI.RegisterPlugin("bash",            std::make_shared<BashPluginStepParser>(&uCI));
    uCI.RegisterPlugin("asciidoc",        std::make_shared<AsciidocPluginStepParser>(&uCI));
    uCI.RegisterPlugin("docmd",           std::make_shared<DocmdPluginStepParser>(&uCI));
    uCI.RegisterPlugin("doxygen",         std::make_shared<DoxygenPluginStepParser>(&uCI));
    uCI.RegisterPlugin("beamer",          std::make_shared<BeamerPluginStepParser>(&uCI));
    uCI.RegisterPlugin("plantuml",        std::make_shared<PlantumlPluginStepParser>(&uCI));
    uCI.RegisterPlugin("pikchr",          std::make_shared<PikchrPluginStepParser>(&uCI));
    uCI.RegisterPlugin("mermaid",         std::make_shared<MermaidPluginStepParser>(&uCI));
    uCI.RegisterPlugin("git_deploy",      std::make_shared<GitDeployPluginStepParser>(&uCI));
    uCI.RegisterPlugin("git_publish",     std::make_shared<GitPublishPluginStepParser>(&uCI));
    uCI.RegisterPlugin("mkdocs_material", std::make_shared<MkdocsMaterialPluginStepParser>(&uCI));
    uCI.RegisterPlugin("cppcheck",        std::make_shared<CppCheckPluginStepParser>(&uCI));
    uCI.RegisterPlugin("cpp",             std::make_shared<CppPluginStepParser>(&uCI));
    uCI.RegisterPlugin("clang-tidy",      std::make_shared<ClangTidyPluginStepParser>(&uCI));
    uCI.RegisterPlugin("clang-format",    std::make_shared<ClangFormatPluginStepParser>(&uCI));
    uCI.RegisterPlugin("vhdl-format",     std::make_shared<VHDLFormatPluginStepParser>(&uCI));
    uCI.RegisterPlugin("golang",          std::make_shared<GolangPluginStepParser>(&uCI));
    uCI.RegisterPlugin("nodejs",           std::make_shared<NodejsPluginStepParser>(&uCI));
    uCI.RegisterPlugin("fetch",           std::make_shared<FetchPluginStepParser>(&uCI));
    uCI.RegisterPlugin("minio",           std::make_shared<MinioPluginStepParser>(&uCI));
    uCI.RegisterPlugin("jfrog",           std::make_shared<JFrogPluginStepParser>(&uCI));
    uCI.RegisterPlugin("flawfinder",      std::make_shared<FlawfinderPluginStepParser>(&uCI));
    uCI.RegisterPlugin("docker_build",    std::make_shared<DocmdPluginStepParser>(&uCI));
    uCI.RegisterPlugin("pandoc",          std::make_shared<PandocPluginStepParser>(&uCI));
    uCI.RegisterPlugin("asciidoc",        std::make_shared<AsciidocPluginStepParser>(&uCI));
    uCI.RegisterPlugin("template",        std::make_shared<TemplatePluginStepParser>(&uCI));
    uCI.RegisterPlugin("raspberry_pico",  std::make_shared<RaspberryPicoPluginStepParser>(&uCI));
    uCI.RegisterPlugin("sent",            std::make_shared<SentPluginStepParser>(&uCI));
    uCI.RegisterPlugin("unsafe",          std::make_shared<UnsafePluginStepParser>(&uCI));
    // clang-format on

    // #79: -s/--skip-plugin temporarily skips the listed plugins.
    auto skipPlugin = std::string{};
    if ((cmdl({"-s", "--skip-plugin"}) >> skipPlugin)) {
      auto skipPlugins = std::set<std::string>{};
      auto ss          = std::stringstream{skipPlugin};
      auto item        = std::string{};
      while (std::getline(ss, item, ',')) {
        if (item.empty()) {
          continue;
        }
        skipPlugins.insert(item);
      }
      if (skipPlugins.empty()) {
        throw std::invalid_argument("The --skip-plugin option requires at least one plugin name");
      }
      const auto registeredPlugins = uCI.PluginNames();
      for (const auto &plugin : skipPlugins) {
        if (not registeredPlugins.count(plugin)) {
          throw std::invalid_argument(std::format("Unknown plugin in --skip-plugin: '{}'", plugin));
        }
      }
      uCI.SetSkipPlugins(skipPlugins);
    }

    loadMicroCIEnvironmentVariables(uCI, envp);
    loadGitlabEnvironmentVariables(uCI, envp);

    std::map<std::string, std::string> helps;
#define MICROCI_HELP(NAME) \
  helps.insert(            \
      make_pair(#NAME, std::string(reinterpret_cast<const char *>(___help_##NAME##_txt), ___help_##NAME##_txt_len)));
    MICROCI_HELP(asciidoc);
    MICROCI_HELP(bash);
    MICROCI_HELP(beamer)
    MICROCI_HELP(clang_format);
    // MICROCI_HELP(clang_format_config);
    MICROCI_HELP(clang_tidy);
    MICROCI_HELP(cpp)
    MICROCI_HELP(cppcheck);
    MICROCI_HELP(default_docker_images);
    MICROCI_HELP(docker_build);
    MICROCI_HELP(docmd);
    MICROCI_HELP(doxygen);
    MICROCI_HELP(fetch);
    MICROCI_HELP(flawfinder);
    MICROCI_HELP(git_deploy);
    // MICROCI_HELP(gitlab_ci);
    MICROCI_HELP(git_publish);
    MICROCI_HELP(golang);
    MICROCI_HELP(nodejs);
    MICROCI_HELP(jfrog);
    MICROCI_HELP(mermaid);
    MICROCI_HELP(minio);
    MICROCI_HELP(mkdocs_material);
    MICROCI_HELP(mkdocs_material_config);
    // MICROCI_HELP(mkdocs_material_index);
    MICROCI_HELP(npm);
    MICROCI_HELP(pandoc);
    MICROCI_HELP(pikchr);
    MICROCI_HELP(plantuml);
    MICROCI_HELP(poppler);
    MICROCI_HELP(raspberry_pico);
    MICROCI_HELP(sent);
    MICROCI_HELP(skip);
    MICROCI_HELP(template);
    MICROCI_HELP(vhdl_format);
#undef MICROCI_HELP

    // Print help and exit
    std::string pluginName{};
    if (cmdl[{"-h", "--help"}] or (cmdl({"-h", "--help"}) >> pluginName)) {
      if (pluginName.empty()) {
        std::cout << microci::banner() << help() << std::endl;
      } else {
        if (pluginName == "external") {  // special case, external is not a plugin
          std::string externalHelp(reinterpret_cast<const char *>(external_help_txt), external_help_txt_len);
          std::cout << externalHelp << std::endl;
        } else if (helps.count(pluginName) == 0) {
          std::cout << "Use microCI --help <pluginName>" << std::endl;
          for (const auto &[name, _] : helps) {
            std::cout << "microCI --help " << name << std::endl;
          }
        } else {
          std::cout << helps.at(pluginName) << std::endl;
        }
      }
      return 0;
    }

    // Alternative path for the configuration file
    auto yamlFileName = std::string{".microCI.yml"};
    cmdl({"-i", "--input"}) >> yamlFileName;

    // After the input file is known, so the editor loads and saves it.
    if (cmdl[{"--editor"}]) {
      return startEmbeddedEditor(yamlFileName);
    }

    auto newConfig = std::string{};
    if ((cmdl({"-c", "--config"}) >> newConfig)) {
      std::multimap<TemplateType, TemplateFile> templates;

#define MICROCI_TPL(APPEND_IF_EXISTS, TYPE, FILE_NAME, FILE_EXTENSION, INCLUDE_VAR_NAME)         \
  templates.insert(                                                                              \
      std::make_pair(TYPE, TemplateFile{FILE_NAME, ___new_##INCLUDE_VAR_NAME##_##FILE_EXTENSION, \
                                        ___new_##INCLUDE_VAR_NAME##_##FILE_EXTENSION##_len, APPEND_IF_EXISTS}));
      // clang-format off
      MICROCI_TPL(false, "gitlab_ci",       ".gitlab-ci.yml", yml, gitlab_ci);
      // clang-format on

      bool isNewConfigFound = false;
      for (const auto &[config, tpl] : templates) {
        if (newConfig == config) {
          isNewConfigFound = true;

          std::ofstream out;
          auto fileName = tpl.fileName;

          auto folderPos = fileName.find_last_of("/");
          if (folderPos != std::string::npos) {
            auto folderName = fileName.substr(0, folderPos);
            debugConsoleBox({std::format("Creating folder '{}'", folderName)});
            std::filesystem::create_directories(folderName);
          }

          if (!tpl.appendIfExists and std::filesystem::exists(fileName)) {
            debugConsoleBox({std::format("File '{}' already exists", fileName)});
            continue;
          } else if (tpl.appendIfExists and std::filesystem::exists(fileName)) {
            debugConsoleBox({std::format("The file '{}' was edited from the template", fileName)});
            std::string step{reinterpret_cast<char *>(tpl.fileContent), tpl.fileSize};
            step.erase(0, step.find("steps:") + 7);
            out.open(fileName, std::ios_base::app);
            out << "\n# --- PLEASE MERGE THE CONTENT BELOW TO YOUR CONFIG ---\n";
            out << step;
          } else {
            debugConsoleBox({std::format("The config file '{}' was created from the template", fileName)});
            out.open(fileName);
            out.write(reinterpret_cast<char *>(tpl.fileContent), tpl.fileSize);
          }
        }
      }
      if (isNewConfigFound) {
        return 0;
      }

      std::vector<std::string> msgs;
      msgs.push_back(std::format("Invalid config type: {}", newConfig));
      for (auto it = templates.begin(), end = templates.end(); it != end; it = templates.upper_bound(it->first)) {
        msgs.push_back(std::format("Use: microCI --config {}", it->first));
      }
      criticalErrorConsoleBox(msgs);
      return -1;
#undef MICROCI_TPL
    }

    // Create or update the configuration file
    auto newType = std::string{};
    if ((cmdl({"-n", "--new"}) >> newType) or cmdl[{"-n", "--new"}]) {
      if (newType.empty()) {
        std::cout << "Use one of the following options: " << std::endl;
        for (const auto &pluginName : uCI.PluginNames()) {
          std::cout << std::format("    microCI --new {:20} microCI --help {}", pluginName, pluginName) << std::endl;
        }
        return 0;
      }

      std::multimap<TemplateType, TemplateFile> templates;

#define MICROCI_TPL(APPEND_IF_EXISTS, TYPE, FILE_NAME, FILE_EXTENSION, INCLUDE_VAR_NAME)         \
  templates.insert(                                                                              \
      std::make_pair(TYPE, TemplateFile{FILE_NAME, ___new_##INCLUDE_VAR_NAME##_##FILE_EXTENSION, \
                                        ___new_##INCLUDE_VAR_NAME##_##FILE_EXTENSION##_len, APPEND_IF_EXISTS}));
      // clang-format off
      MICROCI_TPL(true,  "skip",            ".microCI.yml",  yml, skip);
      MICROCI_TPL(true,  "bash",            ".microCI.yml",  yml, bash);
      MICROCI_TPL(true,  "docmd",           ".microCI.yml",  yml, docmd);
      MICROCI_TPL(true,  "doxygen",         ".microCI.yml",  yml, doxygen);
      MICROCI_TPL(true,  "clang-tidy",      ".microCI.yml",  yml, clang_tidy);
      MICROCI_TPL(true,  "cppcheck",        ".microCI.yml",  yml, cppcheck);
      MICROCI_TPL(true,  "git_deploy",      ".microCI.yml",  yml, git_deploy);
      MICROCI_TPL(true,  "git_publish",     ".microCI.yml",  yml, git_publish);
      MICROCI_TPL(false, "mkdocs_material", "docs/index.md", md,  mkdocs_material_index);
      MICROCI_TPL(true,  "mkdocs_material", ".microCI.yml",  yml, mkdocs_material);
      MICROCI_TPL(false, "mkdocs_material", "mkdocs.yml",    yml, mkdocs_material_config);
      MICROCI_TPL(true,  "npm",             ".microCI.yml",  yml, npm);
      MICROCI_TPL(true,  "plantuml",        ".microCI.yml",  yml, plantuml);
      MICROCI_TPL(true,  "pikchr",          ".microCI.yml",  yml, pikchr);
      MICROCI_TPL(true,  "mermaid",         ".microCI.yml",  yml, mermaid);
      MICROCI_TPL(true,  "vhdl-format",     ".microCI.yml",  yml, vhdl_format);
      MICROCI_TPL(true,  "cpp",             ".microCI.yml",  yml, cpp);
      MICROCI_TPL(true,  "golang",          ".microCI.yml",  yml, golang);
      MICROCI_TPL(true,  "nodejs",           ".microCI.yml",  yml, nodejs);
      MICROCI_TPL(true,  "clang-format",    ".microCI.yml",  yml, clang_format);
      MICROCI_TPL(false, "clang-format",    ".clang-format", yml, clang_format_config);
      MICROCI_TPL(true,  "beamer",          ".microCI.yml",  yml, beamer);
      MICROCI_TPL(true,  "fetch",           ".microCI.yml",  yml, fetch);
      MICROCI_TPL(true,  "minio",           ".microCI.yml",  yml, minio);
      MICROCI_TPL(true,  "jfrog",           ".microCI.yml",  yml, jfrog);
      MICROCI_TPL(true,  "flawfinder",      ".microCI.yml",  yml, flawfinder);
      MICROCI_TPL(true,  "docker_build",    ".microCI.yml",  yml, docker_build);
      MICROCI_TPL(true,  "asciidoc",        ".microCI.yml",  yml, asciidoc);
      MICROCI_TPL(true,  "pandoc",          ".microCI.yml",  yml, pandoc);
      MICROCI_TPL(true,  "template",        ".microCI.yml",  yml, template);
      MICROCI_TPL(true,  "raspberry_pico",  ".microCI.yml",  yml, raspberry_pico);
      MICROCI_TPL(true,  "sent",            ".microCI.yml",  yml, sent);
      MICROCI_TPL(true,  "poppler",         ".microCI.yml",  yml, poppler);
      MICROCI_TPL(true,  "unsafe",          ".microCI.yml",  yml, unsafe);
      // clang-format on
#undef MICROCI_TPL

      bool isNewPluginFound = false;
      for (const auto &[type, tpl] : templates) {
        if (newType == type) {
          isNewPluginFound = true;
          mergeTemplateToFile(yamlFileName, type, tpl);
        }
      }

      if (isNewPluginFound) {
        return 0;  // All done
      }
      std::vector<std::string> msgs;
      msgs.push_back(std::format("Invalid plugin type: {}", newType));
      msgs.push_back("");
      for (auto it = templates.begin(), end = templates.end(); it != end; it = templates.upper_bound(it->first)) {
        msgs.push_back(std::format("microCI --new {}", it->first));
      }
      criticalErrorConsoleBox(msgs);
      return 1;
    }

    auto external = std::string{};
    if ((cmdl({"-e", "--external"}) >> external)) {
      std::multimap<TemplateType, TemplateFile> templates;
#define MICROCI_TPL(APPEND_IF_EXISTS, TYPE, FILE_NAME, FILE_EXTENSION, INCLUDE_VAR_NAME)              \
  templates.insert(                                                                                   \
      std::make_pair(TYPE, TemplateFile{FILE_NAME, ___external_##INCLUDE_VAR_NAME##_##FILE_EXTENSION, \
                                        ___external_##INCLUDE_VAR_NAME##_##FILE_EXTENSION##_len, APPEND_IF_EXISTS}));
      // clang-format off
      MICROCI_TPL(true, "argh",          ".microCI.yml", yml, argh);
      MICROCI_TPL(true, "doctest",       ".microCI.yml", yml, doctest);
      MICROCI_TPL(true, "fmt",           ".microCI.yml", yml, fmt);
      MICROCI_TPL(true, "jwt-cpp",       ".microCI.yml", yml, jwt_cpp);
      MICROCI_TPL(true, "lyra",          ".microCI.yml", yml, lyra);
      MICROCI_TPL(true, "nlohmann_json", ".microCI.yml", yml, nlohmann_json);
      MICROCI_TPL(true, "spdlog",        ".microCI.yml", yml, spdlog);
      MICROCI_TPL(true, "cpp-httplib",   ".microCI.yml", yml, cpp_httplib);
      // clang-format on
#undef MICROCI_TPL

      bool isExternalFound = false;
      for (const auto &[type, tpl] : templates) {
        if (external == type) {
          isExternalFound = true;
          std::cout.write(reinterpret_cast<char *>(tpl.fileContent), tpl.fileSize);
          mergeTemplateToFile(yamlFileName, type, tpl);
        }
      }
      if (isExternalFound) {
        return 0;  // All done
      }

      std::vector<std::string> msgs;
      msgs.push_back(std::format("Invalid external: {}", external));
      msgs.push_back("");
      for (auto it = templates.begin(), end = templates.end(); it != end; it = templates.upper_bound(it->first)) {
        msgs.push_back(std::format("microCI --external {}", it->first));
      }
      criticalErrorConsoleBox(msgs);
      return 1;
    }

    if (!std::filesystem::exists(yamlFileName)) {
      auto msg = std::format("The input file '{}' was not found", yamlFileName);
      criticalErrorConsoleBox({msg});
      return 1;
    }

    auto onlyStep = std::string{};
    if ((cmdl({"-O", "--only"}) >> onlyStep)) {
      uCI.SetOnlyStep(onlyStep);
    }

    auto onlyStepNumber = std::string{};
    if ((cmdl({"-N", "--number"}) >> onlyStepNumber)) {
      auto onlyStepNumbers = std::set<std::size_t>{};
      auto ss              = std::stringstream{onlyStepNumber};
      auto item            = std::string{};
      while (std::getline(ss, item, ',')) {
        if (item.empty()) {
          continue;
        }
        onlyStepNumbers.insert(std::stoul(item));
      }
      if (onlyStepNumbers.empty()) {
        throw std::invalid_argument("The --number option requires at least one step number");
      }
      uCI.SetOnlyStepNumber(onlyStepNumbers);
    }

    auto onlyStepHash = std::string{};
    if ((cmdl({"-x", "--hash"}) >> onlyStepHash)) {
      uCI.SetOnlyStepHash(yamlFileName, onlyStepHash);
    }

    auto altHome = std::string{};
    if ((cmdl({"-H", "--home"}) >> altHome)) {
      uCI.SetAltHome(altHome);
    }

    if (!uCI.ReadConfig(yamlFileName)) {
      std::cout << microci::banner() << std::endl;
      auto msg = std::format("Failure reading the file '{}'", yamlFileName);
      criticalErrorConsoleBox({msg});
      return 1;
    }

    if (cmdl[{"-l", "--list"}]) {
      std::cout << uCI.List(yamlFileName) << std::endl;
      return 0;
    }

    // Generate activity diagram and exit
    if (cmdl[{"-A", "--activity-diagram"}]) {
      std::cout << uCI.ActivityDiagram(yamlFileName) << std::endl;
      return 0;
    }

    if (cmdl[{"-T", "--test-config"}]) {
      return uCI.IsValid() ? 0 : 1;
    }

    if (cmdl[{"-U", "--update-db"}]) {
      if (uCI.IsValid() and std::filesystem::exists("/opt/microCI/db.json")) {
        json dbJson;
        {
          std::ifstream jsonFile("/opt/microCI/db.json");
          jsonFile >> dbJson;
        }
        auto CI = YAML::LoadFile(yamlFileName);

        std::string pwd = std::filesystem::absolute(yamlFileName).parent_path().lexically_normal().string();
        if (pwd.at(pwd.size() - 1) == '/') {
          pwd.erase(pwd.size() - 1);  // remove a barra no final
        }

        auto gitRemoteOrigin   = std::string{};
        auto gitConfigFilename = pwd + "/.git/config";
        if (std::filesystem::exists(gitConfigFilename)) {
          ini::IniFile gitConfigIni;
          gitConfigIni.load(gitConfigFilename);
          gitRemoteOrigin = gitConfigIni["remote \"origin\""]["url"].as<std::string>();
        }

        debugConsoleBox({std::format("PWD: {}", pwd)});
        debugConsoleBox({std::format("Git config: {}", gitConfigFilename)});
        debugConsoleBox({std::format("Git origin: {}", gitRemoteOrigin)});

        auto pwdRepoId = std::string{"_"};  // avoid keys starting with a number

        EVP_MD_CTX *mdctx;
        unsigned char *md5_digest;
        unsigned int md5_digest_len = EVP_MD_size(EVP_md5());
        mdctx                       = EVP_MD_CTX_new();
        EVP_DigestInit_ex(mdctx, EVP_md5(), nullptr);
        EVP_DigestUpdate(mdctx, pwd.c_str(), pwd.size());
        md5_digest = static_cast<unsigned char *>(OPENSSL_malloc(md5_digest_len));
        EVP_DigestFinal_ex(mdctx, md5_digest, &md5_digest_len);
        EVP_MD_CTX_free(mdctx);

        static const char hexchars[] = "0123456789abcdef";
        for (unsigned int i = 0; i < md5_digest_len; ++i) {
          unsigned char b = md5_digest[i];
          char hex[3];
          hex[0] = hexchars[b >> 4];
          hex[1] = hexchars[b & 0xF];
          hex[2] = 0;
          pwdRepoId.append(hex);
        }
        pwdRepoId = pwdRepoId.substr(0, 7);

        dbJson["repos"][pwdRepoId]["path"]   = pwd;
        dbJson["repos"][pwdRepoId]["origin"] = gitRemoteOrigin;

        size_t stepNo = 0;
        for (auto step : CI["steps"]) {
          debugConsoleBox({std::format("{} {}", stepNo, step["name"].as<std::string>())});
          dbJson["repos"][pwdRepoId]["steps"][stepNo]["name"]   = step["name"].as<std::string>();
          dbJson["repos"][pwdRepoId]["steps"][stepNo]["plugin"] = step["plugin"]["name"].as<std::string>();
          dbJson["repos"][pwdRepoId]["steps"][stepNo]["only"]   = bool(step["only"]);
          if (step["description"]) {
            dbJson["repos"][pwdRepoId]["steps"][stepNo]["description"] = step["description"].as<std::string>();
          }
          ++stepNo;
        }

        {
          std::ofstream jsonFile("/opt/microCI/db.json");
          jsonFile << dbJson.dump(2);
        }
      }
      return 0;
    }

    std::cout << uCI.ToString();
  } catch (std::invalid_argument &e) {
    criticalErrorConsoleBox({e.what()});
    return 1;
  } catch (std::runtime_error &e) {
    criticalErrorConsoleBox({e.what()});
    return 1;
  } catch (...) {
    criticalErrorConsoleBox({"Unknown exception"});
    return 1;
  }
  return 0;
}
