/**
 * @file sum_matrix.cpp
 * @brief Реализация метода SumMatrix класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

void S21Matrix::SumMatrix(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw S21MatrixDifferSize(
        "Can't add given matrices: matrices must be of an equal size");
  }
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] += other.matrix_[i][j];
    }
  }
}
