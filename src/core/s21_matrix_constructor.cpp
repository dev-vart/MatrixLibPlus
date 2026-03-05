/**
 * @file matrix_constructor.cpp
 * @brief Реализация конструкторов и вспомогательных методов выделения памяти
 * класса S21Matrix.
 * @author Давид lubeemka Вартанян
 * @details Содержит определения:
 *          - конструктора по умолчанию;
 *          - конструктора с параметрами;
 *          - конструктора копирования;
 *          - конструктора перемещения;
 *          - приватного метода AllocMatrix, используемого для выделения памяти.
 */

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

void S21Matrix::AllocMatrix() noexcept {
  matrix_ = new double*[rows_]();  // () для заполнения нулями
  for (int i = 0; i < rows_; ++i) {
    matrix_[i] = new double[cols_]();
  }
}

S21Matrix::S21Matrix() noexcept : rows_(2), cols_(2), matrix_(nullptr) {
  AllocMatrix();
}

S21Matrix::S21Matrix(int rows, int cols) : matrix_(nullptr) {
  if (rows < 1 || cols < 1) {
    throw S21MatrixInvalidError("Matrix size can't be less than 1");
  }
  rows_ = rows;
  cols_ = cols;
  AllocMatrix();
}

// copy constructor
S21Matrix::S21Matrix(const S21Matrix& other) noexcept
    : rows_(other.rows_), cols_(other.cols_), matrix_(nullptr) {
  AllocMatrix();

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
}

// std::move constructor
S21Matrix::S21Matrix(S21Matrix&& other) noexcept
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}
