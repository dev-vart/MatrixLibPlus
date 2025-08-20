#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

#include <cstdlib>

#include "s21_matrix_exception.h"

#define S21_NULL nullptr

#define OK 0
#define INVALID_MATRIX 1
#define CALC_ERROR 2

#define SUCCESS 1
#define FAILURE 0
#define EPSILON 1e-7

// ❌ 🟡 ✅

class S21Matrix {
 private:
  int rows_, cols_;
  double** matrix_;

 public:
  S21Matrix();                        // ❌
  S21Matrix(int rows, int cols);      // ✅
  S21Matrix(const S21Matrix& other);  // ❌
  S21Matrix(S21Matrix&& other);       // ❌
  ~S21Matrix();                       // ✅

  // core funcs
  bool EqMatrix(const S21Matrix& other);   // ❌
  void SumMatrix(const S21Matrix& other);  // ❌
  void SubMatrix(const S21Matrix& other);  // ❌
  void MulNumber(const double num);        // ❌
  void MulMatrix(const S21Matrix& other);  // ❌
  S21Matrix Transpose();                   // ❌
  S21Matrix CalcComplements();             // ❌
  double Determinant();                    // ❌
  S21Matrix InverseMatrix();               // ❌

  // addon funcs
  void Fill(const double num);  // ❌
  void Print();                 // ❌
  void Input();                 // ❌
  bool IsValid();               // ❌

  //  private:
  // void FreeRows(int rows);
};

#endif
