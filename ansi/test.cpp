
// Common ANSI Codes
// Here are some of the most commonly used codes:
//
// Text Styles:
//
// 0 → Reset
// 1 → Bold
// 4 → Underline
// 5 → Blink (may not work on all terminals)
// 7 → Inverse (reversed colors)
//
// Text Colors (Foreground):
//
// 30 → Black
// 31 → Red
// 32 → Green
// 33 → Yellow
// 34 → Blue
// 35 → Magenta
// 36 → Cyan
// 37 → White
//
// Background Colors:
//
// 40 → Black
// 41 → Red
// 42 → Green
// 43 → Yellow
// 44 → Blue
// 45 → Magenta
// 46 → Cyan
// 47 → White

#include <format>
#include <iostream>

int main() {
  for (auto background : {40, 41, 42, 43, 44, 45, 46, 47}) {
    for (auto foreground : {30, 31, 32, 33, 34, 35, 36, 37}) {
      std::cout << "Background: " << background << " Foreground: " << foreground << std::endl;
      for (auto style : {1, 4, 5, 7}) {
        std::cout << std::format("\033[{};{};{}m style {} \033[0m", style, background, foreground, style);
      }
      std::cout << std::endl;
    }
  }
  // std::cout << "\033[31mThis is red text\033[0m" << std::endl;
  // std::cout << "\033[32mThis is green text\033[0m" << std::endl;
  return 0;
}
