#include <iostream>

#include "s21_matrix_oop.h"

int main() {
  // int m;
  std::cout << "Hello, world!\n";
  // S21Matrix* A = new S21Matrix(3,3);
  S21Matrix A(5, 5);
  S21Matrix B(3, 3);
  S21Matrix C{};
  // C.Print(); // Why is it -1.83255e-06 ?
  A.Fill(4.5);

  B.Fill(1);
  A.Print();
  B.Print();
  // A.MulMatrix(B);
  std::cout << "after" << "\n";
  A = B;
  A.Print();
  B.Print();
  C.Print();
  return 0;
}
