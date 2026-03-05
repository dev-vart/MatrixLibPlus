/**
 * @file determinant.cpp
 * @brief Реализация методов вычисления определителя класса S21Matrix.
 * @author Давид lubeemka Вартанян
 * @details Содержит определения:
 *          - публичного метода Determinant(),
 *          - приватных вспомогательных методов:
 *              DeterminantRecursiveHelper,
 *              DeterminantSize2,
 *              DeterminantSize3,
 *              DeterminantSizeLarge.
 *          Алгоритм использует рекурсивное разложение по первой строке
 *          для матриц размером больше 3, а для размеров 1–3 применяются
 *          оптимизированные формулы.
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

double S21Matrix::Determinant() const {
  if (rows_ != cols_) {
    throw S21MatrixNotSquare(
        "Determinant can be calculated for square matrices only");
  }
  return DeterminantRecursiveHelper();
}

double S21Matrix::DeterminantRecursiveHelper() const noexcept {
  int matrix_size = rows_;
  double det{};

  switch (matrix_size) {
    case 1:
      det = matrix_[0][0];
      break;
    case 2:
      det = DeterminantSize2();
      break;
    case 3:
      det = DeterminantSize3();
      break;
    default:
      det += DeterminantSizeLarge(matrix_size);
      break;
  }

  return det;
}

double S21Matrix::DeterminantSize2() const noexcept {
  return matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
}

double S21Matrix::DeterminantSize3() const noexcept {
  return matrix_[0][0] * matrix_[1][1] * matrix_[2][2] +
         matrix_[0][1] * matrix_[1][2] * matrix_[2][0] +
         matrix_[1][0] * matrix_[2][1] * matrix_[0][2] -
         matrix_[0][2] * matrix_[1][1] * matrix_[2][0] -
         matrix_[1][2] * matrix_[2][1] * matrix_[0][0] -
         matrix_[0][1] * matrix_[1][0] * matrix_[2][2];
}

double S21Matrix::DeterminantSizeLarge(const int matrix_size) const noexcept {
  double detsum{};
  for (int j = 0; j < matrix_size; ++j) {
    S21Matrix minor = MinorCalcHelper(1, j + 1);
    double minor_det = minor.DeterminantRecursiveHelper();
    double minor_sign = (j % 2 == 0) ? 1 : -1;
    detsum += minor_sign * matrix_[0][j] * minor_det;
  }
  return detsum;
}
