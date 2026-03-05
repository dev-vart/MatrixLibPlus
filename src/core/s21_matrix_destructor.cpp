/**
 * @file destructor.cpp
 * @brief Реализация деструктора и вспомогательного метода FreeMatrix класса
 * S21Matrix.
 * @author Давид lubeemka Вартанян
 * @details Содержит определения:
 *          - деструктора ~S21Matrix();
 *          - приватного метода FreeMatrix(), освобождающего динамическую
 * память.
 */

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
