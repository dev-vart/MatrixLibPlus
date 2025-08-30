#include "../s21_matrix_oop.h"

void S21Matrix::FreeMatrix() noexcept {
  if (matrix_) {
    for (int i = 0; i < rows_; ++i) {
      delete[] matrix_[i];
    }
    delete[] matrix_;
  }
}

S21Matrix::~S21Matrix() { FreeMatrix(); }
