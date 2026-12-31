# microCI Help

The basic usage can be obtained by passing the `--help` option:

```
microCI --help



                           ░░░░░░░░░░░░░░░░░
                           ░░░░░░░█▀▀░▀█▀░░░
                           ░░░█░█░█░░░░█░░░░
                           ░░░█▀▀░▀▀▀░▀▀▀░░░
                           ░░░▀░░░░░░░░░░░░░
                           ░░░░░░░░░░░░░░░░░
                             microCI 0.61.0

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

Fetch external options:
  -e,--external argh
    C++ Argh! A minimalist argument handler
    https://github.com/adishavit/argh.git

  -e,--external cpp-httplib
    A C++ header-only HTTP/HTTPS server and client library
    https://raw.githubusercontent.com/yhirose/cpp-httplib/refs/heads/master/httplib.h

  -e,--external doctest
    The fastest feature-rich C++11/14/17/20/23 single-header testing framework
    https://github.com/doctest/doctest.git

  -e,--external fmt
    A modern formatting library
    https://github.com/fmtlib/fmt/archive/refs/tags/12.2.0.tar.gz

  -e,--external jwt-cpp
    A header only library for creating and validating json web tokens in c++
    https://github.com/Thalhammer/jwt-cpp.git

  -e,--external lyra
    A simple to use, composable, command line parser for C++ 11 and beyond
    https://github.com/bfgroup/Lyra.git

  -e,--external nlohmann_json
    JSON for Modern C++
    https://github.com/nlohmann/json.git

  -e,--external spdlog
    Fast C++ logging library.
    https://github.com/gabime/spdlog/archive/refs/tags/v1.17.0.tar.gz


```
