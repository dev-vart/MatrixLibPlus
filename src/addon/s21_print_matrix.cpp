/**
 * @file print.cpp
 * @brief Реализация метода Print класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include <iostream>

#include "../s21_matrix_oop.h"

void S21Matrix::Print() const noexcept {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      std::cout << matrix_[i][j];
      if (j != cols_ - 1) std::cout << " ";
    }
    std::cout << "\n";
  }
}
