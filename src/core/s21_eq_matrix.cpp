/**
 * @file eq_matrix.cpp
 * @brief Реализация метода EqMatrix класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include <cmath>

#include "../s21_matrix_oop.h"

bool S21Matrix::EqMatrix(const S21Matrix& other) const noexcept {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    return false;
  }
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      if (std::fabs(matrix_[i][j] - other.matrix_[i][j]) > kEpsilon) {
        return false;
      }
    }
  }
  return true;
}
