#include "../s21_matrix_oop.h"

void S21Matrix::Fill(const double num) {}

// int s21_fill_matrix(matrix_t *A, double num, matrix_t *result) {
//   int exit_code = OK;
//   if (!s21_is_valid_matrix(A) || !result) {
//     return INVALID_MATRIX;
//   }
//   if (A != result) {
//     exit_code = s21_create_matrix(A->rows, A->columns, result);
//   }
//   for (int i = 0; i < A->rows && exit_code == OK; ++i) {
//     for (int j = 0; j < A->columns; ++j) {
//       result->matrix[i][j] = num;
//     }
//   }
//   return exit_code;
// }
