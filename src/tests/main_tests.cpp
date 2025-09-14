#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <stdexcept>

#include "../s21_matrix_exception.h"
#include "../s21_matrix_oop.h"

// using namespace std;

class MainTests : public testing::Test {
 public:
  S21Matrix *A3, *B3, *C3;
  S21Matrix *A4, *B4, *C4;
  double *res;

  // аналог конструктора
  void SetUp() {
    A3 = new S21Matrix(3, 3);
    B3 = new S21Matrix(3, 3);
    C3 = new S21Matrix(3, 3);
    A4 = new S21Matrix(4, 4);
    B4 = new S21Matrix(4, 4);
    C4 = new S21Matrix(4, 4);
    res = new double{};
  }

  // аналог деструктора
  void TearDown() {
    delete A3;
    delete B3;
    delete C3;
    delete A4;
    delete B4;
    delete C4;
    delete res;
  }
};

////////////////
// Constructors
////////////////

TEST_F(MainTests, ConstructorsDefault) {
  S21Matrix A;

  EXPECT_EQ(A.getRows(), 2);
  EXPECT_EQ(A.getCols(), 2);
}

TEST_F(MainTests, ConstructorsParam) {
  S21Matrix A(3, 7);

  EXPECT_EQ(A.getRows(), 3);
  EXPECT_EQ(A.getCols(), 7);
}

TEST_F(MainTests, ConstructorsParamError) {
  EXPECT_THROW(S21Matrix A(-1, 7), S21MatrixInvalidError);
}

TEST_F(MainTests, ConstructorsCopy) {
  A3->Fill(99);
  S21Matrix newA3 = *A3;

  EXPECT_EQ(newA3.getRows(), 3);
  EXPECT_EQ(newA3.getCols(), 3);
  EXPECT_TRUE(newA3.EqMatrix(*A3));
}

TEST_F(MainTests, ConstructorsMove) {
  A3->Fill(99);
  S21Matrix newA3 = std::move(*A3);

  EXPECT_EQ(newA3.getRows(), 3);
  EXPECT_EQ(newA3.getCols(), 3);
  EXPECT_EQ(A3->matrix_, nullptr);
  EXPECT_EQ(A3->rows_, 0);
  EXPECT_EQ(A3->cols_, 0);
}

////////////////
// EqMatrix
////////////////

TEST_F(MainTests, EqMatrixEqual1) {
  // S21Matrix (*A3), (*B3);

  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 356;
  (*A3)(1, 1) = 488;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = 2.000000;
  (*B3)(1, 0) = 356.0;
  (*B3)(1, 1) = 488.000000;

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, EqMatrixEqual2) {
  (*A3)(0, 0) = 1.00000011;
  (*A3)(0, 1) = 2.00000012;
  (*A3)(1, 0) = 3.00000013;
  (*A3)(1, 1) = 4.00000014;

  (*B3)(0, 0) = 1.00000015;
  (*B3)(0, 1) = 2.00000016;
  (*B3)(1, 0) = 3.00000017;
  (*B3)(1, 1) = 4.00000018;

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, EqMatrixNotEqual1) {
  (*A3)(0, 0) = 1.0000001;
  (*A3)(0, 1) = 2.0000001;
  (*A3)(1, 0) = 5.0000001;
  (*A3)(1, 1) = 4.0000001;

  (*B3)(0, 0) = 1.0000003;
  (*B3)(0, 1) = 2.0000005;
  (*B3)(1, 0) = 3.0000008;
  (*B3)(1, 1) = 4.0000002;

  EXPECT_FALSE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, EqMatrixNotEqual2) {
  (*A3)(0, 0) = 1.0;
  (*A3)(0, 1) = 2.0;
  (*A3)(1, 0) = 3.0;
  (*A3)(1, 1) = 4.0;

  (*B3)(0, 0) = 1.0;
  (*B3)(0, 1) = 2.0;
  (*B3)(1, 0) = 3.0;
  (*B3)(1, 1) = 5.0;

  EXPECT_FALSE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, EqMatrixDiffSize) {
  S21Matrix A(3, 3), B(3, 8);

  EXPECT_FALSE(A.EqMatrix(B));
}

////////////////
// SumMatrix
////////////////

TEST_F(MainTests, SumMatrix) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = 2;
  (*B3)(1, 0) = 3;
  (*B3)(1, 1) = 5;

  (*C3)(0, 0) = 2;
  (*C3)(0, 1) = 4;
  (*C3)(1, 0) = 6;
  (*C3)(1, 1) = 9;

  A3->SumMatrix(*B3);

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, SumMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(A3->SumMatrix(newA), S21MatrixDifferSize);
}

////////////////
// SubMatrix
////////////////

TEST_F(MainTests, SubMatrix) {
  (*A3)(0, 0) = 6;
  (*A3)(0, 1) = 7;
  (*A3)(1, 0) = 8;
  (*A3)(1, 1) = 9;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = 2;
  (*B3)(1, 0) = 3;
  (*B3)(1, 1) = 5;

  (*C3)(0, 0) = 5;
  (*C3)(0, 1) = 5;
  (*C3)(1, 0) = 5;
  (*C3)(1, 1) = 4;

  A3->SubMatrix(*B3);

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, SubMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(A3->SubMatrix(newA), S21MatrixDifferSize);
}

////////////////
// MulNumber
////////////////

TEST_F(MainTests, MulNumber) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  (*B3)(0, 0) = 2;
  (*B3)(0, 1) = 4;
  (*B3)(1, 0) = 6;
  (*B3)(1, 1) = 8;

  A3->MulNumber(2);

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

////////////////
// Mulmatrix
////////////////

TEST_F(MainTests, MulMatrix) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 4;
  (*A3)(1, 0) = 2;
  (*A3)(1, 1) = 5;
  (*A3)(2, 0) = 3;
  (*A3)(2, 1) = 6;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = -1;
  (*B3)(0, 2) = 1;
  (*B3)(1, 0) = 2;
  (*B3)(1, 1) = 3;
  (*B3)(1, 2) = 4;

  (*C3)(0, 0) = 9;
  (*C3)(0, 1) = 11;
  (*C3)(0, 2) = 17;
  (*C3)(1, 0) = 12;
  (*C3)(1, 1) = 13;
  (*C3)(1, 2) = 22;
  (*C3)(2, 0) = 15;
  (*C3)(2, 1) = 15;
  (*C3)(2, 2) = 27;

  A3->MulMatrix(*B3);

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, MulMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(A3->MulMatrix(newA), S21MatrixCalcError);
}

////////////////
// Transpose
////////////////

TEST_F(MainTests, Transpose) {
  S21Matrix newA(3, 2), newB(2, 3);

  newA(0, 0) = 1;
  newA(0, 1) = 4;
  newA(1, 0) = 2;
  newA(1, 1) = 5;
  newA(2, 0) = 3;
  newA(2, 1) = 6;

  newB(0, 0) = 1;
  newB(0, 1) = 2;
  newB(0, 2) = 3;
  newB(1, 0) = 4;
  newB(1, 1) = 5;
  newB(1, 2) = 6;

  EXPECT_TRUE(newA.Transpose().EqMatrix(newB));
}

////////////////
// Determinant
////////////////

TEST_F(MainTests, Determinant1) {
  *res = 0;
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  ASSERT_NEAR(A3->Determinant(), *res, S21Matrix::kEpsilon);
}

TEST_F(MainTests, Determinant2) {
  (*A4)(0, 0) = 299;
  (*A4)(0, 1) = 1;
  (*A4)(0, 2) = 31;
  (*A4)(0, 3) = 1;
  (*A4)(1, 0) = 1;
  (*A4)(1, 1) = 4;
  (*A4)(1, 2) = 3;
  (*A4)(1, 3) = 1;
  (*A4)(2, 0) = 0;
  (*A4)(2, 1) = 1;
  (*A4)(2, 2) = 1;
  (*A4)(2, 3) = 9;
  (*A4)(3, 0) = 9;
  (*A4)(3, 1) = 9;
  (*A4)(3, 2) = 1;
  (*A4)(3, 3) = 1;

  *res = 66858;

  ASSERT_NEAR(A4->Determinant(), *res, S21Matrix::kEpsilon);
}

TEST_F(MainTests, DeterminantSize1) {
  S21Matrix newA(1, 1);

  *res = 555;
  newA(0, 0) = 555;

  ASSERT_NEAR(newA.Determinant(), *res, S21Matrix::kEpsilon);
}

TEST_F(MainTests, DeterminantSize2) {
  S21Matrix newA(2, 2);

  *res = -50621.34;
  newA(0, 0) = 555.1;
  newA(0, 1) = 666.5;
  newA(1, 0) = 77.7;
  newA(1, 1) = 2.1;

  ASSERT_NEAR(newA.Determinant(), *res, S21Matrix::kEpsilon);
}

TEST_F(MainTests, DeterminantError) {
  S21Matrix newA(3, 5);

  EXPECT_THROW(newA.Determinant(), S21MatrixCalcError);
}

////////////////
// CalcComplements
////////////////

TEST_F(MainTests, CalcComplements1) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(0, 2) = 3;
  (*A3)(1, 0) = 0;
  (*A3)(1, 1) = 4;
  (*A3)(1, 2) = 2;
  (*A3)(2, 0) = 5;
  (*A3)(2, 1) = 2;
  (*A3)(2, 2) = 1;

  (*B3)(0, 0) = 0;
  (*B3)(0, 1) = 10;
  (*B3)(0, 2) = -20;
  (*B3)(1, 0) = 4;
  (*B3)(1, 1) = -14;
  (*B3)(1, 2) = 8;
  (*B3)(2, 0) = -8;
  (*B3)(2, 1) = -2;
  (*B3)(2, 2) = 4;

  *A3 = A3->CalcComplements();

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, CalcComplementsSize1) {
  S21Matrix newA(1, 1), newB(1, 1);

  newA(0, 0) = 66;
  newB(0, 0) = 1;

  newA = newA.CalcComplements();

  EXPECT_TRUE(newA.EqMatrix(newB));
}

TEST_F(MainTests, CalcComplementsError) {
  S21Matrix newA(3, 5);

  EXPECT_THROW(newA.CalcComplements(), S21MatrixCalcError);
}

////////////////
// MinorMatrix
////////////////

TEST_F(MainTests, MinorMatrixError) {
  S21Matrix newA(3, 5);

  EXPECT_THROW(newA.MinorMatrix(3, 5), S21MatrixCalcError);
}

////////////////
// InverseMatrix
////////////////

TEST_F(MainTests, InverseMatrix1) {
  (*A3)(0, 0) = 2;
  (*A3)(0, 1) = 5;
  (*A3)(0, 2) = 7;
  (*A3)(1, 0) = 6;
  (*A3)(1, 1) = 3;
  (*A3)(1, 2) = 4;
  (*A3)(2, 0) = 5;
  (*A3)(2, 1) = -2;
  (*A3)(2, 2) = -3;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = -1;
  (*B3)(0, 2) = 1;
  (*B3)(1, 0) = -38;
  (*B3)(1, 1) = 41;
  (*B3)(1, 2) = -34;
  (*B3)(2, 0) = 27;
  (*B3)(2, 1) = -29;
  (*B3)(2, 2) = 24;

  EXPECT_EQ(A3->InverseMatrix(), *B3);
}

TEST_F(MainTests, InverseMatrixError1) {
  S21Matrix newA(3, 5);

  EXPECT_THROW(newA.InverseMatrix(), S21MatrixNotSquare);
}

TEST_F(MainTests, InverseMatrixError2) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(0, 2) = 3;
  (*A3)(1, 0) = 4;
  (*A3)(1, 1) = 5;
  (*A3)(1, 2) = 6;
  (*A3)(2, 0) = 7;
  (*A3)(2, 1) = 8;
  (*A3)(2, 2) = 9;

  EXPECT_THROW(A3->InverseMatrix(), S21MatrixCalcError);
}

////////////////
// Input
////////////////

TEST_F(MainTests, Input1) {
  (*B3)(0, 0) = 2;
  (*B3)(0, 1) = 3;
  (*B3)(0, 2) = 4;
  (*B3)(1, 0) = 5;
  (*B3)(1, 1) = 6;
  (*B3)(1, 2) = 7;
  (*B3)(2, 0) = 8;
  (*B3)(2, 1) = 9;
  (*B3)(2, 2) = 1;

  FILE *file = freopen("tests/input_test.txt", "r", stdin);
  ASSERT_NE(file, nullptr) << "Failed to redirect stdin to input_test.txt";

  A3->Input();

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

////////////////
// Input
////////////////

TEST_F(MainTests, Print) {
  (*B3)(0, 0) = 2;
  (*B3)(0, 1) = 3;
  (*B3)(0, 2) = 4;
  (*B3)(1, 0) = 5;
  (*B3)(1, 1) = 6;
  (*B3)(1, 2) = 7;
  (*B3)(2, 0) = 8;
  (*B3)(2, 1) = 9;
  (*B3)(2, 2) = 1;

  A3->Print();
}

////////////////
// Mutators
////////////////

TEST_F(MainTests, MutatorsGet1) {
  EXPECT_EQ(A3->getRows(), 3);
  EXPECT_EQ(A3->getCols(), 3);
}

TEST_F(MainTests, MutatorsSetRows) {
  EXPECT_NE(A3->rows_, 9);
  A3->setRows(9);
  EXPECT_EQ(A3->rows_, 9);
}

TEST_F(MainTests, MutatorsSetCols) {
  EXPECT_NE(A3->cols_, 5);
  A3->setCols(5);
  EXPECT_EQ(A3->cols_, 5);
}

TEST_F(MainTests, MutatorsSetSize1) {
  EXPECT_NE(A3->rows_, 6);
  EXPECT_NE(A3->cols_, 7);
  A3->setSize(6, 7);
  EXPECT_EQ(A3->rows_, 6);
  EXPECT_EQ(A3->cols_, 7);
}

TEST_F(MainTests, MutatorsSetSize2) {
  EXPECT_NE(A3->rows_, 8);
  EXPECT_NE(A3->cols_, 8);
  A3->setSize(8);
  EXPECT_EQ(A3->rows_, 8);
  EXPECT_EQ(A3->cols_, 8);
}

TEST_F(MainTests, MutatorsSetSameRows) {
  A3->setRows(3);
  EXPECT_EQ(A3->rows_, 3);
}

TEST_F(MainTests, MutatorsSetSameCols) {
  A3->setCols(3);
  EXPECT_EQ(A3->cols_, 3);
}

TEST_F(MainTests, MutatorsSetSameSize1) {
  A3->setSize(3, 3);
  EXPECT_EQ(A3->rows_, 3);
  EXPECT_EQ(A3->cols_, 3);
}

TEST_F(MainTests, MutatorsSetSameSize2) {
  A3->setSize(3);
  EXPECT_EQ(A3->rows_, 3);
  EXPECT_EQ(A3->cols_, 3);
}

TEST_F(MainTests, MutatorsSetRowsError) {
  EXPECT_THROW(A3->setRows(-1), S21MatrixNonPositiveSize);
}

TEST_F(MainTests, MutatorsSetColsError) {
  EXPECT_THROW(A3->setCols(-3), S21MatrixNonPositiveSize);
}

TEST_F(MainTests, MutatorsSetSize1Error) {
  EXPECT_THROW(A3->setSize(0, 0), S21MatrixNonPositiveSize);
}

TEST_F(MainTests, MutatorsSetSize2Error) {
  EXPECT_THROW(A3->setSize(-6), S21MatrixNonPositiveSize);
}

////////////////
// Operators
////////////////

TEST_F(MainTests, OperatorMulMatrix) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 4;
  (*A3)(1, 0) = 2;
  (*A3)(1, 1) = 5;
  (*A3)(2, 0) = 3;
  (*A3)(2, 1) = 6;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = -1;
  (*B3)(0, 2) = 1;
  (*B3)(1, 0) = 2;
  (*B3)(1, 1) = 3;
  (*B3)(1, 2) = 4;

  (*C3)(0, 0) = 9;
  (*C3)(0, 1) = 11;
  (*C3)(0, 2) = 17;
  (*C3)(1, 0) = 12;
  (*C3)(1, 1) = 13;
  (*C3)(1, 2) = 22;
  (*C3)(2, 0) = 15;
  (*C3)(2, 1) = 15;
  (*C3)(2, 2) = 27;

  *A3 = *A3 * *B3;

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, OperatorMulMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(*A3 = *A3 * newA, S21MatrixCalcError);
}

TEST_F(MainTests, OperatorCombMulMatrix) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 4;
  (*A3)(1, 0) = 2;
  (*A3)(1, 1) = 5;
  (*A3)(2, 0) = 3;
  (*A3)(2, 1) = 6;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = -1;
  (*B3)(0, 2) = 1;
  (*B3)(1, 0) = 2;
  (*B3)(1, 1) = 3;
  (*B3)(1, 2) = 4;

  (*C3)(0, 0) = 9;
  (*C3)(0, 1) = 11;
  (*C3)(0, 2) = 17;
  (*C3)(1, 0) = 12;
  (*C3)(1, 1) = 13;
  (*C3)(1, 2) = 22;
  (*C3)(2, 0) = 15;
  (*C3)(2, 1) = 15;
  (*C3)(2, 2) = 27;

  *A3 *= *B3;

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, OperatorCombMulMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(*A3 *= newA, S21MatrixCalcError);
}

TEST_F(MainTests, OperatorMulNumber1) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  (*B3)(0, 0) = 3;
  (*B3)(0, 1) = 6;
  (*B3)(1, 0) = 9;
  (*B3)(1, 1) = 12;

  *A3 = 3 * *A3;

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, OperatorMulNumber2) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  (*B3)(0, 0) = 2;
  (*B3)(0, 1) = 4;
  (*B3)(1, 0) = 6;
  (*B3)(1, 1) = 8;

  *A3 = *A3 * 2;

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, OperatorCombMulNumber1) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  (*B3)(0, 0) = 3;
  (*B3)(0, 1) = 6;
  (*B3)(1, 0) = 9;
  (*B3)(1, 1) = 12;

  *A3 *= 3;

  EXPECT_TRUE(A3->EqMatrix(*B3));
}

TEST_F(MainTests, OperatorSumMatrix) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = 2;
  (*B3)(1, 0) = 3;
  (*B3)(1, 1) = 5;

  (*C3)(0, 0) = 2;
  (*C3)(0, 1) = 4;
  (*C3)(1, 0) = 6;
  (*C3)(1, 1) = 9;

  *A3 = *A3 + *B3;

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, OperatorSumMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(*A3 = *A3 + newA;, S21MatrixDifferSize);
}

TEST_F(MainTests, OperatorCombSumMatrix) {
  (*A3)(0, 0) = 1;
  (*A3)(0, 1) = 2;
  (*A3)(1, 0) = 3;
  (*A3)(1, 1) = 4;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = 2;
  (*B3)(1, 0) = 3;
  (*B3)(1, 1) = 5;

  (*C3)(0, 0) = 2;
  (*C3)(0, 1) = 4;
  (*C3)(1, 0) = 6;
  (*C3)(1, 1) = 9;

  *A3 += *B3;

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, OperatorCombSumMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(*A3 += newA;, S21MatrixDifferSize);
}

TEST_F(MainTests, OperatorSubMatrix) {
  (*A3)(0, 0) = 6;
  (*A3)(0, 1) = 7;
  (*A3)(1, 0) = 8;
  (*A3)(1, 1) = 9;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = 2;
  (*B3)(1, 0) = 3;
  (*B3)(1, 1) = 5;

  (*C3)(0, 0) = 5;
  (*C3)(0, 1) = 5;
  (*C3)(1, 0) = 5;
  (*C3)(1, 1) = 4;

  *A3 = *A3 - *B3;

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, OperatorSubMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(*A3 = *A3 - newA;, S21MatrixDifferSize);
}

TEST_F(MainTests, OperatorCombSubMatrix) {
  (*A3)(0, 0) = 6;
  (*A3)(0, 1) = 7;
  (*A3)(1, 0) = 8;
  (*A3)(1, 1) = 9;

  (*B3)(0, 0) = 1;
  (*B3)(0, 1) = 2;
  (*B3)(1, 0) = 3;
  (*B3)(1, 1) = 5;

  (*C3)(0, 0) = 5;
  (*C3)(0, 1) = 5;
  (*C3)(1, 0) = 5;
  (*C3)(1, 1) = 4;

  *A3 -= *B3;

  EXPECT_TRUE(A3->EqMatrix(*C3));
}

TEST_F(MainTests, OperatorCombSubMatrixError) {
  S21Matrix newA(4, 4);

  EXPECT_THROW(*A3 -= newA;, S21MatrixDifferSize);
}

TEST_F(MainTests, OperatorCopy) {
  A3->Fill(99);
  *B3 = *A3;

  EXPECT_EQ(B3->getRows(), 3);
  EXPECT_EQ(B3->getCols(), 3);
  EXPECT_TRUE(B3->EqMatrix(*A3));
}

TEST_F(MainTests, OperatorCopy1) {
  A3->Fill(99);
  *A3 = *A3;

  EXPECT_EQ(A3->getRows(), 3);
  EXPECT_EQ(A3->getCols(), 3);
  EXPECT_TRUE(A3->EqMatrix(*A3));
}

TEST_F(MainTests, OperatorMove) {
  A3->Fill(99);
  *B3 = std::move(*A3);

  EXPECT_EQ(B3->getRows(), 3);
  EXPECT_EQ(B3->getCols(), 3);
  EXPECT_EQ(A3->matrix_, nullptr);
  EXPECT_EQ(A3->rows_, 0);
  EXPECT_EQ(A3->cols_, 0);
}

TEST_F(MainTests, OperatorMove2) {
  A3->Fill(99);
  *A3 = std::move(*A3);

  EXPECT_EQ(A3->getRows(), 3);
  EXPECT_EQ(A3->getCols(), 3);
  EXPECT_NE(A3->matrix_, nullptr);
}

TEST_F(MainTests, OperatorEqNotEqual1) { EXPECT_FALSE(*A4 == *B3); }

TEST_F(MainTests, OperatorEqNotEqual2) {
  (*A3)(0, 0) = 1.0;
  (*A3)(0, 1) = 2.0;
  (*A3)(1, 0) = 3.0;
  (*A3)(1, 1) = 4.0;

  (*B3)(0, 0) = 1.0;
  (*B3)(0, 1) = 2.0;
  (*B3)(1, 0) = 3.0;
  (*B3)(1, 1) = 5.0;

  EXPECT_FALSE(*A3 == *B3);
}

TEST_F(MainTests, OperatorIndexError) {
  EXPECT_THROW((*A3)(-9, 1), std::out_of_range);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);

  return RUN_ALL_TESTS();
}