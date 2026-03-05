/**
 * @file sub_matrix.cpp
 * @brief Реализация метода SubMatrix класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

void S21Matrix::SubMatrix(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw S21MatrixDifferSize(
        "Can't sub given matrices: matrices must be of an equal size");
  }
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] -= other.matrix_[i][j];
    }
  }
}
