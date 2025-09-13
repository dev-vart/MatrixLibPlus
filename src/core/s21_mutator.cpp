#include <exception>

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

void S21Matrix::setRows(const int rows) {
  if (rows < 1) {
    throw S21MatrixNonPositiveSize("Matrix size can't be less than 1");
  }
  if (rows == rows_) {
    return;
  }

  S21Matrix result(rows, cols_);

  exportTo(result);

  *this = std::move(result);
}

void S21Matrix::setCols(const int cols) {
  if (cols < 1) {
    throw S21MatrixNonPositiveSize("Matrix size can't be less than 1");
  }
  if (cols == cols_) {
    return;
  }

  S21Matrix result(rows_, cols);

  exportTo(result);

  *this = std::move(result);
}

void S21Matrix::setSize(const int rows, const int cols) {
  if (rows < 1 || cols < 1) {
    throw S21MatrixNonPositiveSize("Matrix size can't be less than 1");
  }
  if (rows == rows_ && cols == cols_) {
    return;
  }
  S21Matrix result(rows, cols);
  exportTo(result);
  *this = std::move(result);
}

void S21Matrix::setSize(const int size) {
  if (size < 1) {
    throw S21MatrixNonPositiveSize("Matrix size can't be less than 1");
  }
  if (size == rows_ && size == cols_) {
    return;
  }
  S21Matrix result(size, size);
  exportTo(result);
  *this = std::move(result);
}

void S21Matrix::exportTo(const S21Matrix& other) noexcept {
  for (int i = 0; i < other.rows_; ++i) {
    for (int j = 0; j < other.cols_; ++j) {
      if (i < rows_ && j < cols_) {
        other.matrix_[i][j] = matrix_[i][j];
      }
    }
  }
}