#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "../s21_matrix_oop.h"
#include "../s21_matrix_exception.h"

// using namespace std;

class MainTests : public testing::Test {
 public:
  S21Matrix *A3, *B3;

  // аналог конструктора
  void SetUp() {
    A3 = new S21Matrix(3, 3);
    B3 = new S21Matrix(3, 3);
  }

  // аналог деструктора
  void TearDown() {
    delete A3;
    delete B3;
  }
};

TEST(TestGroupName, Subtest1) {
  // MainTests
  int num = 1;

  // Act
  num = num + 2;

  // Assert
  EXPECT_TRUE(num == 3);
}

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

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);

  return RUN_ALL_TESTS();
}