/**
 * @file mul_matrix.cpp
 * @brief Реализация метода MulMatrix класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

void S21Matrix::MulMatrix(const S21Matrix& other) {
  if (cols_ != other.rows_) {
    throw S21MatrixCalcError(
        "Can't multiply given matrices: number of columns in the first matrix "
        "must be equal to the number of rows in the second matrix");
  }

  S21Matrix result(rows_, other.cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < other.cols_; ++j) {
      result.matrix_[i][j] = 0.0;
      for (int k = 0; k < cols_; ++k) {
        result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
      }
    }
  }

  *this = std::move(result);
}
