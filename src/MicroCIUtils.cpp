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

#include <cctype>
#include <format>
#include <stdexcept>
#include <string>

// Baked in by src/Makefile (-DMICROCI_BUILD_INFO="..."); the empty fallback
// covers builds done outside that flow (e.g. from a source tarball).
#ifndef MICROCI_BUILD_INFO
#define MICROCI_BUILD_INFO ""
#endif

namespace microci {

using std::string;

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto buildInfoLabel() -> std::string {
  // Shown as "build: <info>" below the banner; empty when the build info is
  // unavailable (e.g. built outside a git checkout).
  const std::string buildInfo{MICROCI_BUILD_INFO};
  return buildInfo.empty() ? std::string{} : std::format("build: {}", buildInfo);
}

auto banner() -> std::string {
  auto buildLine = std::string{};
  if (const auto label = buildInfoLabel(); !label.empty()) {
    // Center the label under the ASCII box with std::format's centered spec.
    buildLine = std::format("{:^73}\n", label);
  }
  return std::format(R"(


                           ░░░░░░░░░░░░░░░░░
                           ░░░░░░░█▀▀░▀█▀░░░
                           ░░░█░█░█░░░░█░░░░
                           ░░░█▀▀░▀▀▀░▀▀▀░░░
                           ░░░▀░░░░░░░░░░░░░
                           ░░░░░░░░░░░░░░░░░
                             microCI {}
{})",
                     microCI_version, buildLine);
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto version() -> std::string { return std::format("v{}", microCI_version); }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto replaceAll(std::string str, const std::string &from, const std::string &to) -> std::string {
  auto &&pos = str.find(from, size_t{});
  while (pos != std::string::npos) {
    str.replace(pos, from.length(), to);
    pos = str.find(from, pos + to.length());
  }
  return str;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto sanitizeName(const std::string &name) -> std::string {
  auto ret = name;

  // Replace accented characters with unaccented versions
  std::map<std::string, std::string> tr = {{"ç", "c"}, {"á", "a"}, {"ã", "a"}, {"ê", "e"}, {"ó", "o"}, {"õ", "o"}};
  for (auto const &[from, to] : tr) {
    size_t pos = 0;
    while ((pos = ret.find(from, pos)) != std::string::npos) {
      ret.replace(pos, from.length(), to);
      pos += to.length();
    }
  }

  // Convert everything to lowercase
  transform(ret.begin(), ret.end(), ret.begin(), [](unsigned char c) -> int { return tolower(c); });

  // Characters not allowed are replaced by _
  const auto allowedChars = "abcdefghijklmnopqrstuvwxyz01234567890";
  size_t found            = ret.find_first_not_of(allowedChars);
  while (found != std::string::npos) {
    ret[found] = '_';
    found      = ret.find_first_not_of(allowedChars, found + 1);
  }
  return ret;
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto stepRequiredValue(const YAML::Node &step, const std::string &var) -> std::string {
  if (!step[var]) {
    throw std::invalid_argument(std::format("Field {} not found in step", var));
  }
  return step[var].as<std::string>();
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto stepOptionalValue(const YAML::Node &step, const std::string &var, const std::string &defaultValue) -> std::string {
  if (step[var]) {
    return step[var].as<std::string>();
  } else {
    return defaultValue;
  }
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto stepName(const YAML::Node &step) -> std::string { return stepRequiredValue(step, "name"); }

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
auto stepDescription(const YAML::Node &step, const std::string &defaultValue) -> std::string {
  return stepOptionalValue(step, "description", defaultValue);
}

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
namespace {

auto escapeDoubleQuoted(const std::string &text) -> std::string {
  std::string ret;
  for (const auto c : text) {
    if (c == '"' || c == '\\' || c == '$' || c == '`') {
      ret.push_back('\\');
    }
    ret.push_back(c);
  }
  return ret;
}

// Makes text safe to embed inside the double-quoted echo lines of a console box.
auto escapeForConsole(const std::string &text) -> std::string {
  std::string ret;
  for (const auto c : text) {
    if (c == '"' || c == '\\' || c == '$' || c == '`') {
      ret += std::format("\\x{:02x}", static_cast<unsigned char>(c));
    } else {
      ret.push_back(c);
    }
  }
  return ret;
}

// Translates a GitHub-Workflow-like expression into a POSIX shell condition.
// Supported contexts: env.NAME, git.commitSha, git.origin, git.commitMsg, git.branch.
// Throws std::invalid_argument when the expression is not valid.
class StepIfTranslator {
 public:
  explicit StepIfTranslator(const std::string &expression) : mExpr(expression) {}

  auto translate() -> std::string {
    std::string result;
    while (true) {
      skipSpaces();
      if (mPos < mExpr.size() && (mExpr[mPos] == '(' || mExpr[mPos] == ')')) {
        fail("parentheses are not supported in 'if' expressions");
      }
      if (!result.empty()) {
        result += " ";
      }
      result += parseTerm();
      skipSpaces();
      if (mPos >= mExpr.size()) {
        break;
      }
      if (mExpr.compare(mPos, 2, "&&") == 0) {
        result += " &&";
        mPos += 2;
      } else if (mExpr.compare(mPos, 2, "||") == 0) {
        result += " ||";
        mPos += 2;
      } else {
        fail(std::format("unexpected character '{}'", mExpr[mPos]));
      }
    }
    return result;
  }

 private:
  [[noreturn]] void fail(const std::string &message) const {
    throw std::invalid_argument(
        std::format("Invalid 'if' expression [{}]: {}", escapeForConsole(mExpr), escapeForConsole(message)));
  }

  void skipSpaces() {
    while (mPos < mExpr.size() && std::isspace(static_cast<unsigned char>(mExpr[mPos])) != 0) {
      ++mPos;
    }
  }

  auto parseQuoted() -> std::string {
    const auto quote = mExpr[mPos];
    ++mPos;
    std::string text;
    while (mPos < mExpr.size() && mExpr[mPos] != quote) {
      text.push_back(mExpr[mPos]);
      ++mPos;
    }
    if (mPos >= mExpr.size()) {
      fail("unbalanced quote");
    }
    ++mPos;
    return std::format("\"{}\"", escapeDoubleQuoted(text));
  }

  [[nodiscard]] static auto isValidEnvName(const std::string &name) -> bool {
    if (name.empty() || !(std::isalpha(static_cast<unsigned char>(name.front())) != 0 || name.front() == '_')) {
      return false;
    }
    for (const auto c : name) {
      if (!(std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_')) {
        return false;
      }
    }
    return true;
  }

  auto parseOperand() -> std::string {
    skipSpaces();
    if (mPos >= mExpr.size()) {
      fail("unexpected end of expression");
    }
    const auto c = mExpr[mPos];
    if (c == '\'' || c == '"') {
      return parseQuoted();
    }
    if (std::isdigit(static_cast<unsigned char>(c)) != 0 || c == '-') {
      std::string number;
      while (mPos < mExpr.size() &&
             (std::isdigit(static_cast<unsigned char>(mExpr[mPos])) != 0 || mExpr[mPos] == '.')) {
        number.push_back(mExpr[mPos]);
        ++mPos;
      }
      return std::format("\"{}\"", number);
    }
    if (std::isalpha(static_cast<unsigned char>(c)) != 0 || c == '_') {
      std::string word;
      while (mPos < mExpr.size() &&
             (std::isalnum(static_cast<unsigned char>(mExpr[mPos])) != 0 || mExpr[mPos] == '_' || mExpr[mPos] == '.')) {
        word.push_back(mExpr[mPos]);
        ++mPos;
      }
      if (word.rfind("env.", 0) == 0) {
        auto name = word.substr(4);
        if (!isValidEnvName(name)) {
          fail(std::format("invalid environment variable name '{}' (expected env.NAME)", word));
        }
        return std::format("\"${{{}:-}}\"", name);
      }
      if (word == "git.commitSha") {
        return "\"${MICROCI_GIT_COMMIT_SHA:-}\"";
      }
      if (word == "git.origin") {
        return "\"${MICROCI_GIT_ORIGIN:-}\"";
      }
      if (word == "git.commitMsg") {
        return "\"${MICROCI_GIT_COMMIT_MSG:-}\"";
      }
      if (word == "git.branch") {
        return "\"$(git rev-parse --abbrev-ref HEAD)\"";
      }
      fail(std::format(
          "unknown context '{}' (supported: env.NAME, git.commitSha, git.origin, git.commitMsg, git.branch)", word));
    }
    fail(std::format("unexpected character '{}'", c));
  }

  auto parseTerm() -> std::string {
    skipSpaces();
    bool negate = false;
    if (mPos < mExpr.size() && mExpr[mPos] == '!') {
      negate = true;
      ++mPos;
    }
    auto left = parseOperand();
    skipSpaces();
    std::string op;
    if (mExpr.compare(mPos, 2, "==") == 0) {
      op = "=";
      mPos += 2;
    } else if (mExpr.compare(mPos, 2, "!=") == 0) {
      op = "!=";
      mPos += 2;
    } else {
      if (negate) {
        return std::format("[ ! {} ]", left);
      }
      return std::format("[ {} ]", left);
    }
    auto right = parseOperand();
    if (negate) {
      return std::format("[ ! {} {} {} ]", left, op, right);
    }
    return std::format("[ {} {} {} ]", left, op, right);
  }

  const std::string &mExpr;
  std::size_t mPos = 0;
};

}  // namespace

// ----------------------------------------------------------------------
//
// ----------------------------------------------------------------------
// Translates the step-level 'if' property into a POSIX shell condition.
// GitHub-Workflow-like expressions (using env./git./==/!=/&&/||/!) are
// translated; anything else is passed through verbatim as raw shell.
auto translateStepIf(const std::string &expression) -> std::string {
  const auto usesContextSyntax =
      expression.find("env.") != std::string::npos || expression.find("git.") != std::string::npos ||
      expression.find("==") != std::string::npos || expression.find("!=") != std::string::npos ||
      expression.find("&&") != std::string::npos || expression.find("||") != std::string::npos ||
      (!expression.empty() && expression.front() == '!');
  if (!usesContextSyntax) {
    return expression;  // Raw shell condition, used verbatim
  }
  StepIfTranslator translator{expression};
  return translator.translate();
}

}  // namespace microci
