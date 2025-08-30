#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"
// #include "../tests/fake_alloc.h"

S21Matrix::S21Matrix() noexcept : rows_(2), cols_(2), matrix_(nullptr) {
  matrix_ = new double*[rows_];
  for (int i = 0; i < rows_; ++i) {
    matrix_[i] = new double[cols_];
  }
}

S21Matrix::S21Matrix(int rows, int cols)
    : rows_(rows), cols_(cols), matrix_(nullptr) {
  if (rows < 1 || cols < 1) {
    throw S21MatrixInvalidError();
  }
  matrix_ = new double*[rows];
  for (int i = 0; i < rows; ++i) {
    matrix_[i] = new double[cols];
  }
}
