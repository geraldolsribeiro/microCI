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

#ifndef CONSOLE_BOX_HPP
#define CONSOLE_BOX_HPP

#include <iostream>
#include <string>
#include <string_view>
#include <vector>

enum class ConsoleLogLevel { Trace, Debug, Info, Warn, Error, Critical, Off };

// Sets the global console log level from a level name (case-insensitive:
// trace, debug, info, warn, error, critical, off).
// Returns false when the name is not a recognized level.
bool setConsoleLogLevel(const std::string &levelName);

// True when a message of the given level is visible at the current log level.
bool isConsoleLogLevelEnabled(ConsoleLogLevel messageLevel);

void drawConsoleBox(std::ostream &os, const std::string &title, const std::vector<std::string> &lines);
void drawConsoleBox(const std::string &title, const std::vector<std::string> &lines);
void errorConsoleBox(const std::vector<std::string> &lines);
void criticalErrorConsoleBox(const std::vector<std::string> &lines);
void infoConsoleBox(const std::vector<std::string> &lines);
void debugConsoleBox(const std::vector<std::string> &lines);
#endif
