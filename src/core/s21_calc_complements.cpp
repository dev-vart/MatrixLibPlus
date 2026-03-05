/**
 * @file calc_complements.cpp
 * @brief Реализация метода CalcComplements класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

S21Matrix S21Matrix::CalcComplements() const {
  if (rows_ != cols_) {
    throw S21MatrixNotSquare(
        "Complements can be calculated for square matrices only");
  }

  if (rows_ == 1) {
    S21Matrix result(1, 1);
    result.matrix_[0][0] = 1;
    return result;
  }

  S21Matrix result(rows_, cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      S21Matrix minor = MinorMatrix(i + 1, j + 1);
      result.matrix_[i][j] = minor.Determinant();
      if ((i + j) % 2 != 0) {
        result.matrix_[i][j] *= -1;
      }
    }
  }
  return result;
}
