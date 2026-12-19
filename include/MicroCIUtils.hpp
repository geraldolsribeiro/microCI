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

namespace microci {
auto banner() -> std::string;
// "build: <git describe>" for non-tagged dev builds; empty for release builds
// (exact v<version> tag) or when the build info is unavailable.
auto buildInfoLabel() -> std::string;
auto version() -> std::string;
auto sanitizeName(const std::string &name) -> std::string;
auto stepRequiredValue(const YAML::Node &step, const std::string &var) -> std::string;
auto stepOptionalValue(const YAML::Node &step, const std::string &var, const std::string &defaultValue = "")
    -> std::string;
auto stepName(const YAML::Node &step) -> std::string;
auto stepDescription(const YAML::Node &step, const std::string &defaultDescription = "") -> std::string;
auto replaceAll(std::string str, const std::string &from, const std::string &to) -> std::string;
auto translateStepIf(const std::string &expression) -> std::string;
}  // namespace microci
