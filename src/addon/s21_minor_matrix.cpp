/**
 * @file minor_matrix.cpp
 * @brief Реализация метода MinorMatrix и вспомогательного метода
 * MinorCalcHelper класса S21Matrix.
 * @author Давид lubeemka Вартанян
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

S21Matrix S21Matrix::MinorMatrix(const int row, const int col) const {
  if (rows_ != cols_ || rows_ < 2 || row < 1 || row > rows_ || col < 1 ||
      col > cols_) {
    throw S21MatrixCalcError("Can't calculate a minor for matrix given");
  }
  return MinorCalcHelper(row, col);
}

S21Matrix S21Matrix::MinorCalcHelper(const int row,
                                     const int col) const noexcept {
  S21Matrix minor(rows_ - 1, cols_ - 1);

  for (int i = 0, minor_i = 0; i < rows_; ++i) {
    if (i == row - 1) continue;
    for (int j = 0, minor_j = 0; j < cols_; ++j) {
      if (j == col - 1) continue;
      minor.matrix_[minor_i][minor_j] = matrix_[i][j];
      ++minor_j;
    }
    ++minor_i;
  }
  return minor;
}
