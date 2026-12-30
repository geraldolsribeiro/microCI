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

#include "SentPluginStepParser.hpp"

namespace microci {

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
void SentPluginStepParser::Parse(const YAML::Node &step) {
  auto data = mMicroCI->DefaultDataTemplate();
  data      = parseRunAs(step, data, "user");
  data      = parseNetwork(step, data, "none");

  data["STEP_NAME"]        = stepName(step);
  data["FUNCTION_NAME"]    = sanitizeName(stepName(step));
  data["STEP_DESCRIPTION"] = stepDescription(step, "Render a presentation from a .sent file");
  data["DOCKER_IMAGE"]     = stepDockerImage(step, "intmain/microci_sent:latest");

  // Input file: `source` (preferred) or `input` as alias. sent takes a single
  // file, so a list is rejected with a clear message.
  auto source = std::string{};
  if (step["plugin"]["source"]) {
    if (step["plugin"]["source"].IsSequence()) {
      criticalErrorConsoleBox({std::format("The sent plugin expects a single input file at 'source'")});
      throw std::runtime_error("The sent plugin expects a single input file at 'source'");
    }
    source = step["plugin"]["source"].as<std::string>();
  } else if (step["plugin"]["input"]) {
    source = step["plugin"]["input"].as<std::string>();
  }
  if (source.empty()) {
    criticalErrorConsoleBox({std::format("It is mandatory to specify the sent input file (plugin.source)")});
    throw std::runtime_error("It is mandatory to specify the sent input file (plugin.source)");
  }
  data["SOURCE"] = source;

  // When `output` is set, the PDF is rendered headlessly: the sent-pdf
  // wrapper runs `sent -o` under Xvfb, so no display is needed.
  // Without `output`, sent runs interactively in fullscreen, forwarding the
  // host X11 session (DISPLAY, /tmp/.X11-unix and XAUTHORITY); it also works
  // on Wayland sessions through XWayland.
  auto output = step["plugin"]["output"].as<std::string>("");
  data["OUTPUT_PDF"] = output;

  auto envs = parseEnvs(step);
  beginFunction(data, envs);

  if (output.empty()) {
    mMicroCI->Script() << inja::render(R"(
      if [ -z "${DISPLAY:-}" ]; then
        echo "The sent interactive mode requires the DISPLAY environment variable (X11 or XWayland session)."
        exit 1
      fi
      X11_EXTRA_ARGS=""
      if [ -n "${XAUTHORITY:-}" ]; then
        X11_EXTRA_ARGS="--volume ${XAUTHORITY}:${XAUTHORITY}:ro"
      fi
      # shellcheck disable=SC2140,SC2086
      docker run \
        --interactive \
        --attach stdout \
        --attach stderr \
        --rm \
        --name microci_{{ FUNCTION_NAME }}_{{ RANDOM_8 }} \
        --network {{ DOCKER_NETWORK }} \
        --workdir {{ WORKSPACE }} \
        --volume "${MICROCI_PWD}":{{ WORKSPACE }} \
        --volume /tmp/.X11-unix:/tmp/.X11-unix:ro \
        --env DISPLAY \
        --env XAUTHORITY \
        ${X11_EXTRA_ARGS} \
        --user {{UID}}:{{GID}} \
        {{ DOCKER_IMAGE }} \
        sent '{{ SOURCE }}'
)",
                                        data);
  } else {
    mMicroCI->Script() << inja::render(R"(
      # shellcheck disable=SC2140
      docker run \
        --interactive \
        --attach stdout \
        --attach stderr \
        --rm \
        --name microci_{{ FUNCTION_NAME }}_{{ RANDOM_8 }} \
        --network {{ DOCKER_NETWORK }} \
        --workdir {{ WORKSPACE }} \
        --volume "${MICROCI_PWD}":{{ WORKSPACE }} \
        --user {{UID}}:{{GID}} \
        {{ DOCKER_IMAGE }} \
        sent-pdf '{{ OUTPUT_PDF }}' '{{ SOURCE }}'
)",
                                        data);
  }

  endFunction(data);
}
}  // namespace microci