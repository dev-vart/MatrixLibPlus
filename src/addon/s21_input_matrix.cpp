/**
 * @file input.cpp
 * @brief Реализация методов Input и ValidInputHelper класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include <iostream>
#include <limits>

#include "../s21_matrix_oop.h"

void S21Matrix::Input() noexcept {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] = ValidInputHelper();
    }
  }
}

double S21Matrix::ValidInputHelper() const noexcept {
  double num{};
  std::cin >> num;
  while (std::cin.fail() ||
         (std::cin.peek() != '\n' && std::cin.peek() != ' ')) {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Wrong input. Try again.\n";
    std::cin >> num;
  }
  return num;
}
