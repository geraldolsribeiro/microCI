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

#include "SkipPluginStepParser.hpp"

#include <fstream>

namespace microci {

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void SkipPluginStepParser::Parse(const YAML::Node &step) {
  auto data = mMicroCI->DefaultDataTemplate();
  auto envs = parseEnvs(step);

  data["MICROCI_STEP_SKIP"] = "yes";
  data["STEP_NAME"]         = stepName(step);
  data["STEP_DESCRIPTION"]  = stepDescription(step, "This step will be ignored");
  data["FUNCTION_NAME"]     = sanitizeName(stepName(step));
  // #96: skipped steps never run a container, so their image is resolved
  // (for data completeness) but is not added to the docker pull list.
  data["DOCKER_IMAGE"] = stepDockerImage(step, "", false);

  beginFunction(data, envs);
  mMicroCI->Script() << "      echo 'This step do nothing!'\n";
  endFunction(data);
}
}  // namespace microci
