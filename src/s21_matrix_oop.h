#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

// #include <cmath>     // UNCOMMENT LATER
#include <iostream>  // UNCOMMENT LATER

// #include "s21_matrix_exception.h"  // UNCOMMENT LATER

// #define OK 0
// #define INVALID_MATRIX 1
// #define CALC_ERROR 2

// #define SUCCESS 1
// #define FAILURE 0
// #define S21_NULL nullptr
// #define EPSILON 1e-7

// ❌ 🟡 ✅

class S21Matrix {
  static constexpr double kEpsilon = 1e-7;

 private:
  int rows_, cols_;
  double** matrix_;

 public:
  // constructors destructors
  S21Matrix() noexcept;               // ✅
  S21Matrix(int rows, int cols);      // ✅
  S21Matrix(const S21Matrix& other);  // ❌
  S21Matrix(S21Matrix&& other);       // ❌
  ~S21Matrix() noexcept;              // ✅

  // core funcs
  bool EqMatrix(const S21Matrix& other) const noexcept;          // ✅
  void SumMatrix(const S21Matrix& other);                        // ✅
  void SubMatrix(const S21Matrix& other);                        // ✅
  void MulNumber(const double num);                              // ✅
  void MulMatrix(const S21Matrix& other);                        // ✅
  S21Matrix Transpose() const noexcept;                          // ❌
  S21Matrix CalcComplements() const;                             // ❌
  double Determinant() const;                                    // ❌
  S21Matrix InverseMatrix() const;                               // ❌
  S21Matrix MinorMatrix(const int row, const int column) const;  // ❌

  // operators
  S21Matrix& operator=(const S21Matrix& other) noexcept;  // ✅
  S21Matrix& operator=(S21Matrix&& other) noexcept;       // ✅ // std::move()
  S21Matrix operator+(const S21Matrix& other) const;      // ✅
  S21Matrix operator-(const S21Matrix& other) const;      // ✅
  bool operator==(const S21Matrix& other) const;          // ✅
  // operator* : matrix * num; matrix * matrix; num * matrix; // ❌
  // operator+=                                               // ❌
  // operator-=                                               // ❌
  // operator*=                                               // ❌
  // operator(i, j)                                           // ❌

  // addon funcs
  void Fill(const double num) noexcept;  // ✅
  void Input() noexcept;                 // ❌
  void Print() const noexcept;           // ✅
  bool IsValid() const noexcept;         // ❌

 private:
  // helpers
  void AllocMatrix() noexcept;               // ✅
  void FreeMatrix() noexcept;                // ✅
  double ValidInputHelper() const noexcept;  // ✅
  S21Matrix MinorCalcHelper(const int row,
                            const int col) const noexcept;            // ✅
  double DeterminantRecursiveHelper() const;                          // ❌
  double DeterminantSize2() const noexcept;                           // ✅
  double DeterminantSize3() const noexcept;                           // ✅
  double DeterminantSizeLarge(const int matrix_size) const noexcept;  // ✅
  // void FreeRows(int rows);
};

#endif
