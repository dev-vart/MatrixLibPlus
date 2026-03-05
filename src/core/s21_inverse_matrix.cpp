/**
 * @file inverse_matrix.cpp
 * @brief Реализация метода InverseMatrix класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

S21Matrix S21Matrix::InverseMatrix() const {
  if (rows_ != cols_) {
    throw S21MatrixNotSquare(
        "Inverse matrix can be calculated for square matrices only");
  }

  double det = Determinant();
  if (det == 0.0) {
    throw S21MatrixCalcError(
        "Inverse matrix can't be calculated for matrices with determinant = 0");
  }

  S21Matrix result = CalcComplements().Transpose();
  result.MulNumber(1 / det);

  return result;
}
