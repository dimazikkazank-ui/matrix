#include <check.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "s21_matrix.h"

START_TEST(create) {
  matrix_t m;
  int result = 0;
  // проверка валидной матрицы
  result = s21_create_matrix(2, 2, &m);
  ck_assert_int_eq(0, result);
  ck_assert_int_eq(0, 0);
  ck_assert_int_eq(0, m.matrix[0][1]);
  ck_assert_int_eq(0, m.matrix[1][0]);
  ck_assert_int_eq(0, m.matrix[1][1]);
  // проверка с аргументом null
  result = s21_create_matrix(2, 2, NULL);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(remove_mtrx) {
  matrix_t m;
  s21_create_matrix(2, 2, &m);
  s21_remove_matrix(&m);
  ck_assert_ptr_null(m.matrix);
}
END_TEST

START_TEST(eq) {
  matrix_t m;
  matrix_t m2;
  // проверка равных матриц
  s21_create_matrix(2, 2, &m);
  s21_create_matrix(2, 2, &m2);
  int result = s21_eq_matrix(&m, &m2);
  ck_assert_int_eq(result, 1);
  // проверка неравных размеров
  s21_create_matrix(3, 3, &m);
  s21_create_matrix(2, 2, &m2);
  result = s21_eq_matrix(&m, &m2);
  ck_assert_int_eq(result, 0);
  // проверка равных размеров, но разных значений
  s21_create_matrix(2, 2, &m);
  s21_create_matrix(2, 2, &m2);
  m2.matrix[0][0] = 1;
  result = s21_eq_matrix(&m, &m2);
  ck_assert_int_eq(result, 0);
  // проверка на null указатель
  result = s21_eq_matrix(&m, NULL);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(sum) {
  // нормальный случай
  matrix_t A;
  matrix_t B;
  matrix_t Result;
  matrix_t Result2;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  s21_create_matrix(2, 2, &B);
  B.matrix[0][0] = 3;
  B.matrix[0][1] = 3;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 3;
  s21_create_matrix(2, 2, &Result);
  s21_sum_matrix(&A, &B, &Result);
  ck_assert_double_eq(Result.matrix[0][0], 5.0);
  ck_assert_double_eq(Result.matrix[0][1], 5.0);
  ck_assert_double_eq(Result.matrix[1][0], 5.0);
  ck_assert_double_eq(Result.matrix[1][0], 5.0);
  // несоответствие размеров
  s21_create_matrix(3, 3, &Result2);
  int result = s21_sum_matrix(&A, &Result2, &Result);
  ck_assert_int_eq(result, 2);
}
END_TEST

START_TEST(sub) {
  // нормальный случай
  matrix_t A;
  matrix_t B;
  matrix_t Result;
  matrix_t Result2;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  s21_create_matrix(2, 2, &B);
  B.matrix[0][0] = 3;
  B.matrix[0][1] = 3;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 3;
  s21_create_matrix(2, 2, &Result);
  s21_sub_matrix(&B, &A, &Result);
  ck_assert_double_eq(Result.matrix[0][0], 1.0);
  ck_assert_double_eq(Result.matrix[0][1], 1.0);
  ck_assert_double_eq(Result.matrix[1][0], 1.0);
  ck_assert_double_eq(Result.matrix[1][0], 1.0);
  // несоответствие размеров
  s21_create_matrix(3, 3, &Result2);
  int result = s21_sub_matrix(&A, &Result2, &Result);
  ck_assert_int_eq(result, 2);
}
END_TEST

START_TEST(mult_n) {
  // нормальный случай
  matrix_t A;
  matrix_t result;
  double number = 2;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 3;
  s21_create_matrix(2, 2, &result);
  s21_mult_number(&A, number, &result);
  ck_assert_double_eq(result.matrix[0][0], 0.0);
  ck_assert_double_eq(result.matrix[0][1], 2.0);
  ck_assert_double_eq(result.matrix[1][0], 4.0);
  ck_assert_double_eq(result.matrix[1][1], 6.0);
}
END_TEST

START_TEST(mult_m) {
  // нормальный случай
  matrix_t A;
  matrix_t B;
  matrix_t result;
  matrix_t fake;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 3, &B);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 6;
  B.matrix[0][0] = 7;
  B.matrix[0][1] = 8;
  B.matrix[0][2] = 9;
  B.matrix[1][0] = 10;
  B.matrix[1][1] = 11;
  B.matrix[1][2] = 12;
  s21_mult_matrix(&A, &B, &result);
  ck_assert_double_eq(result.matrix[0][0], 27.0);
  ck_assert_double_eq(result.matrix[0][1], 30.0);
  ck_assert_double_eq(result.matrix[0][2], 33.0);
  ck_assert_double_eq(result.matrix[1][0], 61.0);
  ck_assert_double_eq(result.matrix[1][1], 68.0);
  ck_assert_double_eq(result.matrix[1][2], 75.0);
  ck_assert_double_eq(result.matrix[2][0], 95.0);
  ck_assert_double_eq(result.matrix[2][1], 106.0);
  ck_assert_double_eq(result.matrix[2][2], 117.0);
  // несоответствие размеров
  s21_create_matrix(3, 3, &fake);
  int Result = s21_mult_matrix(&A, &fake, &result);
  ck_assert_int_eq(Result, 1);
}
END_TEST

START_TEST(transpose) {
  // нормальный случай
  matrix_t A;
  matrix_t result;
  matrix_t fake;
  fake.matrix = NULL;
  s21_create_matrix(3, 2, &A);
  s21_transpose(&A, &result);
  ck_assert_double_eq(result.matrix[0][1], A.matrix[1][0]);
  // null
  int Res = s21_transpose(&fake, &result);
  ck_assert_double_eq(Res, 1);
}
END_TEST

START_TEST(determinant) {
  // нормальный случай
  matrix_t A;
  double result;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 10;
  s21_determinant(&A, &result);
  ck_assert_double_eq(result, -3.0);
}
END_TEST

START_TEST(calc) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &result);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 10;
  s21_calc_complements(&A, &result);
  ck_assert_double_eq(result.matrix[0][0], 2.0);
  ck_assert_double_eq(result.matrix[0][1], 2.0);
  ck_assert_double_eq(result.matrix[0][2], -3.0);
  ck_assert_double_eq(result.matrix[1][0], 4.0);
  ck_assert_double_eq(result.matrix[1][1], -11.0);
  ck_assert_double_eq(result.matrix[1][2], 6.0);
  ck_assert_double_eq(result.matrix[2][0], -3.0);
  ck_assert_double_eq(result.matrix[2][1], 6.0);
  ck_assert_double_eq(result.matrix[2][2], -3.0);
}
END_TEST

START_TEST(inverse) {
  matrix_t A;
  matrix_t result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &result);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  s21_inverse_matrix(&A, &result);
  ck_assert_double_eq(result.matrix[0][0], -2.0);
  ck_assert_double_eq(result.matrix[0][1], 1.0);
  ck_assert_double_eq(result.matrix[1][0], 1.5);
  ck_assert_double_eq(result.matrix[1][1], -0.5);
}
END_TEST

int main(void) {
  Suite *s = suite_create("Matrix Tests");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, create);
  tcase_add_test(tc, remove_mtrx);
  tcase_add_test(tc, eq);
  tcase_add_test(tc, sum);
  tcase_add_test(tc, sub);
  tcase_add_test(tc, mult_n);
  tcase_add_test(tc, mult_m);
  tcase_add_test(tc, transpose);
  tcase_add_test(tc, determinant);
  tcase_add_test(tc, calc);
  tcase_add_test(tc, inverse);
  suite_add_tcase(s, tc);

  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  int number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}