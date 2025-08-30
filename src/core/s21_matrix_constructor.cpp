#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"
// #include "../tests/fake_alloc.h"

void S21Matrix::AllocMatrix() noexcept {
  matrix_ = new double*[rows_];
  for (int i = 0; i < rows_; ++i) {
    matrix_[i] = new double[cols_];
  }
}

S21Matrix::S21Matrix() noexcept : rows_(2), cols_(2), matrix_(nullptr) {
  AllocMatrix();
  Fill(0.0);
}

S21Matrix::S21Matrix(int rows, int cols) : matrix_(nullptr) {
  if (rows < 1 || cols < 1) {
    throw S21MatrixInvalidError();
  }
  rows_ = rows;
  cols_ = cols;
  AllocMatrix();
  Fill(0.0);
}
