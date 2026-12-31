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

#include "PandocPluginStepParser.hpp"

#include <algorithm>
#include <iterator>

namespace microci {

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void PandocPluginStepParser::Parse(const YAML::Node &step) {
  auto output   = std::string{"output.pdf"};
  auto basePath = std::string{"."};
  std::list<std::string> inputList;
  std::list<std::string> optionList;

  // The PDF engine defaults to xelatex (pdflatex is not designed for
  // unicode); the 'pdf_engine' plugin key replaces it (#1).
  if (step["plugin"]["pdf_engine"]) {
    optionList.push_back("--pdf-engine=" + step["plugin"]["pdf_engine"].as<std::string>());
  } else {
    optionList.push_back("--pdf-engine=xelatex");
  }

  if (step["plugin"]["output"]) {
    output = step["plugin"]["output"].as<std::string>();
  }

  if (step["plugin"]["base_path"]) {
    basePath = step["plugin"]["base_path"].as<std::string>();
  }

  if (step["plugin"]["inputs"] && step["plugin"]["inputs"].IsSequence()) {
    std::transform(step["plugin"]["inputs"].begin(), step["plugin"]["inputs"].end(), std::back_inserter(inputList),
                   [](const auto &filename) { return filename.template as<std::string>(); });
  }

  if (step["plugin"]["options"] && step["plugin"]["options"].IsSequence()) {
    std::transform(step["plugin"]["options"].begin(), step["plugin"]["options"].end(), std::back_inserter(optionList),
                   [](const auto &opt) { return opt.template as<std::string>(); });
  }

  auto data = mMicroCI->DefaultDataTemplate();
  data      = parseNetwork(step, data, "host");
  data      = parseRunAs(step, data, "user");

  data["STEP_NAME"]        = stepName(step);
  data["FUNCTION_NAME"]    = sanitizeName(stepName(step));
  data["STEP_DESCRIPTION"] = stepDescription(step, "Create documentation using pandoc");
  data["DOCKER_IMAGE"]     = stepDockerImage(step, "intmain/microci_pandoc:latest");
  data["BASE_PATH"]        = basePath;

  auto envs = parseEnvs(step);
  beginFunction(data, envs);

  // pdflatex is not designed for unicode, using xelatex instead
  mMicroCI->Script() << inja::render(R"(
      # shellcheck disable=SC2140
      docker run \
        --user {{UID}}:{{GID}} \
        --interactive \
        --attach stdout \
        --attach stderr \
        --rm \
        --name microci_{{ FUNCTION_NAME }}_{{ RANDOM_8 }} \
        --workdir {{ WORKSPACE }}/{{BASE_PATH}} \
        --volume "${MICROCI_PWD}":{{ WORKSPACE }} \
        --network {{ DOCKER_NETWORK }} \
        {{ DOCKER_IMAGE }} \
)",
                                     data);
  for (const auto &option : optionList) {
    mMicroCI->Script() << "        " << option << " \\\n";
  }
  for (const auto &input : inputList) {
    mMicroCI->Script() << "        " << input << " \\\n";
  }
  mMicroCI->Script() << "        -o " << output << " 2>&1";
  endFunction(data);
}
}  // namespace microci
