#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <iostream>

#include "s21_matrix_exception.h"

class S21Matrix {
  static constexpr double kEpsilon = 1e-7;

 private:
  int rows_, cols_;
  double** matrix_;

 public:
  // constructors destructors
  S21Matrix() noexcept;                        // ✅
  S21Matrix(int rows, int cols);               // ✅
  S21Matrix(const S21Matrix& other) noexcept;  // ✅
  S21Matrix(S21Matrix&& other) noexcept;       // ✅
  ~S21Matrix() noexcept;                       // ✅

  // core funcs
  bool EqMatrix(const S21Matrix& other) const noexcept;          // ✅
  void SumMatrix(const S21Matrix& other);                        // ✅
  void SubMatrix(const S21Matrix& other);                        // ✅
  void MulNumber(const double num);                              // ✅
  void MulMatrix(const S21Matrix& other);                        // ✅
  S21Matrix Transpose() const noexcept;                          // ✅
  S21Matrix CalcComplements() const;                             // ✅
  double Determinant() const;                                    // ✅
  S21Matrix InverseMatrix() const;                               // ✅
  S21Matrix MinorMatrix(const int row, const int column) const;  // ✅

  // operators
  S21Matrix& operator=(const S21Matrix& other) noexcept;   // ✅
  S21Matrix& operator=(S21Matrix&& other) noexcept;        // ✅ // std::move()
  S21Matrix operator+(const S21Matrix& other) const;       // ✅
  S21Matrix operator-(const S21Matrix& other) const;       // ✅
  bool operator==(const S21Matrix& other) const noexcept;  // ✅
  S21Matrix operator*(const S21Matrix& other) const;       // ✅
  friend S21Matrix operator*(const S21Matrix& matrix,
                             const double num) noexcept;  // ✅
  friend S21Matrix operator*(const double num,
                             const S21Matrix& matrix) noexcept;  // ✅
  S21Matrix& operator+=(const S21Matrix& other);                 // ✅
  S21Matrix& operator-=(const S21Matrix& other);                 // ✅
  S21Matrix& operator*=(const S21Matrix& other);                 // ✅
  S21Matrix& operator*=(const double num) noexcept;              // ✅
  double& operator()(const int row, const int col) const;        // ✅

  // accessors and mutators (getters and setters)
  int getRows() const noexcept { return rows_; }  // ✅
  int getCols() const noexcept { return cols_; }  // ✅
  void setRows(const int rows);                   // ✅
  void setCols(const int cols);                   // ✅
  void setSize(const int rows, const int cols);   // ✅
  void setSize(const int size);                   // ✅

  // addon funcs
  void Fill(const double num) noexcept;  // ✅
  void Input() noexcept;                 // ✅
  void Print() const noexcept;           // ✅

 private:
  // helpers
  void AllocMatrix() noexcept;               // ✅
  void FreeMatrix() noexcept;                // ✅
  double ValidInputHelper() const noexcept;  // ✅
  S21Matrix MinorCalcHelper(const int row,
                            const int col) const noexcept;            // ✅
  double DeterminantRecursiveHelper() const noexcept;                 // ✅
  double DeterminantSize2() const noexcept;                           // ✅
  double DeterminantSize3() const noexcept;                           // ✅
  double DeterminantSizeLarge(const int matrix_size) const noexcept;  // ✅
  void ExportTo(const S21Matrix& other) noexcept;                     // ✅

  // friend tests
  FRIEND_TEST(MainTests, ConstructorsMove);
  FRIEND_TEST(MainTests, Determinant1);
  FRIEND_TEST(MainTests, Determinant2);
  FRIEND_TEST(MainTests, DeterminantSize1);
  FRIEND_TEST(MainTests, DeterminantSize2);
  FRIEND_TEST(MainTests, MutatorsSetRows);
  FRIEND_TEST(MainTests, MutatorsSetCols);
  FRIEND_TEST(MainTests, MutatorsSetSize1);
  FRIEND_TEST(MainTests, MutatorsSetSize2);
  FRIEND_TEST(MainTests, MutatorsSetSameRows);
  FRIEND_TEST(MainTests, MutatorsSetSameCols);
  FRIEND_TEST(MainTests, MutatorsSetSameSize1);
  FRIEND_TEST(MainTests, MutatorsSetSameSize2);
  FRIEND_TEST(MainTests, MutatorsSetRowsError);
  FRIEND_TEST(MainTests, MutatorsSetColsError);
  FRIEND_TEST(MainTests, MutatorsSetSize1Error);
  FRIEND_TEST(MainTests, MutatorsSetSize2Error);
  FRIEND_TEST(MainTests, OperatorMove);
  FRIEND_TEST(MainTests, OperatorMove2);
};

// ❌ 🟡 ✅

#endif
