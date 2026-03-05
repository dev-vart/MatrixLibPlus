/**
 * @file fill.cpp
 * @brief Реализация метода Fill класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_oop.h"

void S21Matrix::Fill(const double num) noexcept {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] = num;
    }
  }
}
