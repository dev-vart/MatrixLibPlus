/**
 * @file operators.cpp
 * @brief Реализация операторов класса S21Matrix.
 * @author Давид lubeemka Вартанян
 * @details Содержит определения всех перегруженных операторов:
 *          - копирующего и перемещающего присваивания;
 *          - арифметических операций (сложение, вычитание, умножение на матрицу
 * и число);
 *          - составных операций с присваиванием (+=, -=, *=);
 *          - сравнения (==);
 *          - доступа по индексу с поддержкой отрицательных индексов.
 */

#include <cmath>
#include <exception>
#include <stdexcept>

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

S21Matrix& S21Matrix::operator=(const S21Matrix& other) noexcept {
  if (this == &other) {
    return *this;
  }

  FreeMatrix();

  rows_ = other.rows_;
  cols_ = other.cols_;
  AllocMatrix();

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }

  return *this;
}

// std::move
S21Matrix& S21Matrix::operator=(S21Matrix&& other) noexcept {
  if (this == &other) {
    return *this;
  }

  FreeMatrix();

  rows_ = other.rows_;
  cols_ = other.cols_;
  matrix_ = other.matrix_;

  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;

  return *this;
}

S21Matrix S21Matrix::operator+(const S21Matrix& other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw S21MatrixDifferSize(
        "Can't add given matrices: matrices must be of an equal size");
  }

  // temp variable - will be destroyed after return
  S21Matrix result(rows_, cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      result.matrix_[i][j] = matrix_[i][j] + other.matrix_[i][j];
    }
  }

  return result;
}

S21Matrix S21Matrix::operator-(const S21Matrix& other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw S21MatrixDifferSize(
        "Can't sub given matrices: matrices must be of an equal size");
  }

  // temp variable - will be destroyed after return
  S21Matrix result(rows_, cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      result.matrix_[i][j] = matrix_[i][j] - other.matrix_[i][j];
    }
  }

  return result;
}

bool S21Matrix::operator==(const S21Matrix& other) const noexcept {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    return false;
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      if (std::fabs(matrix_[i][j] - other.matrix_[i][j]) > kEpsilon) {
        return false;
      }
    }
  }
  return true;
}

S21Matrix S21Matrix::operator*(const S21Matrix& other) const {
  if (cols_ != other.rows_) {
    throw S21MatrixCalcError(
        "Can't multiply given matrices: number of columns in the first matrix "
        "must be equal to the number of rows in the second matrix");
  }

  // temp variable - will be destroyed after return
  S21Matrix result(rows_, other.cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < other.cols_; ++j) {
      result.matrix_[i][j] = 0.0;
      for (int k = 0; k < cols_; ++k) {
        result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
      }
    }
  }

  return result;
}

// friend func
S21Matrix operator*(const S21Matrix& m, const double num) noexcept {
  // temp variable - will be destroyed after return
  S21Matrix result(m.rows_, m.cols_);

  for (int i = 0; i < m.rows_; ++i) {
    for (int j = 0; j < m.cols_; ++j) {
      result.matrix_[i][j] = m.matrix_[i][j] * num;
    }
  }

  return result;
}

// friend func
S21Matrix operator*(const double num, const S21Matrix& m) noexcept {
  // temp variable - will be destroyed after return
  S21Matrix result(m.rows_, m.cols_);

  for (int i = 0; i < m.rows_; ++i) {
    for (int j = 0; j < m.cols_; ++j) {
      result.matrix_[i][j] = m.matrix_[i][j] * num;
    }
  }

  return result;
}

S21Matrix& S21Matrix::operator+=(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw S21MatrixDifferSize(
        "Can't add given matrices: matrices must be of an equal size");
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] += other.matrix_[i][j];
    }
  }

  return *this;
}

S21Matrix& S21Matrix::operator-=(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw S21MatrixDifferSize(
        "Can't sub given matrices: matrices must be of an equal size");
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] -= other.matrix_[i][j];
    }
  }

  return *this;
}

S21Matrix& S21Matrix::operator*=(const S21Matrix& other) {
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

  return *this;
}

S21Matrix& S21Matrix::operator*=(const double num) noexcept {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] *= num;
    }
  }
  return *this;
}

double& S21Matrix::operator()(const int row, const int col) const {
  if (row < -rows_ || row >= rows_ || col < -cols_ || col >= cols_) {
    throw std::out_of_range("Matrix index out of range");
  }
  return matrix_[(rows_ + row) % rows_][(cols_ + col) % cols_];
}
