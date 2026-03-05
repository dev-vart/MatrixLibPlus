/**
 * @file transpose.cpp
 * @brief Реализация метода Transpose класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_oop.h"

S21Matrix S21Matrix::Transpose() const noexcept {
  S21Matrix transposed(cols_, rows_);
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      transposed.matrix_[j][i] = matrix_[i][j];
    }
  }
  return transposed;
}
