#include <stddef.h>

#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int return_code = 0;

  if (rows < 1 || columns < 1 || result == NULL) return_code = 1;

  if (!return_code) {
    result->rows = rows;
    result->columns = columns;
    result->matrix = (double **)malloc(rows * sizeof(double *));
    if (result->matrix == NULL) return_code = 2;
    for (int i = 0; i < rows && !return_code; i++) {
      result->matrix[i] = (double *)malloc(columns * sizeof(double));
      if (result->matrix[i] == NULL) {
        for (int j = 0; j < i; j++) free(result->matrix[j]);
        free(result->matrix);
        result->matrix = NULL;
        result->rows = 0;
        result->columns = 0;
        return_code = 2;
      }
    }
    for (int i = 0; i < result->rows && !return_code; i++)
      for (int j = 0; j < result->columns; j++) result->matrix[i][j] = 0.;
  }

  return return_code;
}

void s21_remove_matrix(matrix_t *A) {
  if (A != NULL) {
    if (A->matrix != NULL) {
      for (int i = 0; i < A->rows; i++) {
        free(A->matrix[i]);
        A->matrix[i] = NULL;
      }
      free(A->matrix);
      A->matrix = NULL;
    }
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_is_inf_or_nan(matrix_t *A) {
  int return_code = 0;

  for (int i = 0; i < A->rows && !return_code; i++) {
    for (int j = 0; j < A->columns && !return_code; j++) {
      if (isinf(A->matrix[i][j]) || isnan(A->matrix[i][j])) return_code = 2;
    }
  }

  return return_code;
}

int s21_is_valid_matrices(matrix_t *A, matrix_t *B) {
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL ||
      A->rows < 1 || B->rows < 1 || A->columns < 1 || B->columns < 1)
    return 0;
  return 1;
}

int s21_is_correct_matrix(matrix_t *A) {
  return (A == NULL || A->matrix == NULL || A->rows < 1 || A->columns < 1);
}

int s21_eq_size(matrix_t *A, matrix_t *B) {
  return (A->rows == B->rows && A->columns == B->columns) ? 1 : 0;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (!s21_is_valid_matrices(A, B)) return 0;
  int status = 1;

  if (A->columns != B->columns || A->rows != B->rows) status = 0;

  for (int i = 0; i < A->rows && status == 1; i++) {
    for (int j = 0; j < A->columns && status == 1; j++) {
      // проверка на равенство дробных чисел до 7го знака включительно
      if ((fabs(A->matrix[i][j] - B->matrix[i][j])) >= 1e-7) {
        status = 0;
      }
    }
  }
  return status;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int return_code = 0;
  if (s21_is_correct_matrix(A) || s21_is_correct_matrix(B) || result == NULL)
    return_code = 1;
  else if (!s21_eq_size(A, B) || s21_is_inf_or_nan(A) || s21_is_inf_or_nan(B))
    return_code = 2;
  if (!return_code) {
    return_code = s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; !return_code && i < A->rows; i++) {
      for (int j = 0; !return_code && j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      }
    }
  }
  return return_code;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!s21_is_valid_matrices(A, B) || result == NULL) {
    return 1;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    return 2;
  }

  int error_code = 0;
  error_code = s21_create_matrix(A->rows, A->columns, result);
  if (!error_code) {
    for (int i = 0; i < A->rows && error_code == 0; i++) {
      for (int j = 0; j < A->columns && error_code == 0; j++) {
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
        if (!isfinite(result->matrix[i][j])) {
          error_code = 2;
        }
      }
    }
  }

  return error_code;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (A == NULL || A->matrix == NULL || result == NULL) {
    return 1;
  } else if (!isfinite(number)) {
    return 2;
  }

  int error_code = 0;
  error_code = s21_create_matrix(A->rows, A->columns, result);
  if (!error_code) {
    for (int i = 0; i < A->rows && error_code == 0; i++) {
      for (int j = 0; j < A->columns && error_code == 0; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
        if (!isfinite(result->matrix[i][j])) {
          error_code = 2;
        }
      }
    }
  }

  return error_code;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL ||
      A->rows < 1 || B->rows < 1 || A->columns < 1 || B->columns < 1 ||
      A->columns != B->rows)
    return 1;
  s21_create_matrix(A->rows, B->columns, result);
  for (int i = 0; i < result->rows; i++) {  // Для каждой строки A
    for (int j = 0; j < result->columns; j++) {  // Для каждого столбца B
      result->matrix[i][j] = 0;  // Обнуляем перед суммированием
      for (int k = 0; k < A->columns; k++) {  // Суммируем произведения
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
      }
    }
  }
  return 0;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (A == NULL || A->matrix == NULL || result == NULL) return 1;
  s21_create_matrix(A->columns, A->rows, result);
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }
  return 0;
}

matrix_t *s21_create_minor(int excluded_row, int excluded_column, matrix_t *A) {
  if (A == NULL || A->matrix == NULL) {
    return NULL;
  }

  matrix_t *minor = calloc(1, sizeof(matrix_t));
  if (minor != NULL) {
    if (s21_create_matrix(A->rows - 1, A->columns - 1, minor) == 0) {
      for (int i = 0, minor_row = 0; i < A->rows; i++) {
        if (i != excluded_row) {
          for (int j = 0, minor_column = 0; j < A->columns; j++) {
            if (j != excluded_column) {
              minor->matrix[minor_row][minor_column] = A->matrix[i][j];
              minor_column++;
            }
          }
          minor_row++;
        }
      }
    }
  }
  return minor;
}

int s21_determinant(matrix_t *A, double *result) {
  if (A == NULL || A->matrix == NULL || result == NULL) {
    return 1;
  } else if (A->columns != A->rows) {
    return 2;
  }

  int flag = 0;

  if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[1][0] * A->matrix[0][1];
  } else if (A->rows > 2) {
    int sign = 1;
    *result = 0;
    for (int i = 0; i < A->columns && flag == 0; i++) {
      matrix_t *minor = s21_create_minor(0, i, A);
      if (minor == NULL) {
        flag = 1;
      } else {
        double minor_det = 0;
        flag = s21_determinant(minor, &minor_det);
        if (!flag) {
          *result += sign * A->matrix[0][i] * minor_det;
          sign = -sign;
        }
        s21_remove_matrix(minor);
        free(minor);
        minor = NULL;
      }
    }
  }
  return flag;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (A == NULL || A->matrix == NULL || result == NULL) {
    return 1;
  } else if (A->rows == 1 || A->columns == 1) {
    return 2;
  }
  int flag = 0;
  flag = s21_create_matrix(A->rows, A->columns, result);
  if (!flag) {
    for (int i = 0; i < A->rows && flag == 0; i++) {
      int sign = i % 2 == 0 ? 1 : -1;
      for (int j = 0; j < A->columns && flag == 0; j++) {
        matrix_t *minor = s21_create_minor(i, j, A);
        if (minor == NULL) {
          flag = 1;
        } else {
          double det = 0;
          flag = s21_determinant(minor, &det);
          if (!flag) {
            result->matrix[i][j] = sign * det;
            sign = -sign;
          }
          s21_remove_matrix(minor);
          free(minor);
          minor = NULL;
        }
      }
    }
  }
  return flag;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (A == NULL || A->matrix == NULL || result == NULL) {
    return 1;
  }

  int error_code = 0;
  double det = 0;
  error_code = s21_determinant(A, &det);
  if (!error_code && det != 0 && A->rows == A->columns) {
    if (A->rows == 1) {
      error_code = s21_create_matrix(A->rows, A->columns, result);
      if (!error_code) {
        result->matrix[0][0] = 1 / A->matrix[0][0];
      }
    } else {
      matrix_t temp_algebraic_complements = {0};
      matrix_t transposed_temp_algebraic_complements = {0};
      error_code = s21_calc_complements(A, &temp_algebraic_complements);
      if (!error_code) {
        error_code = s21_transpose(&temp_algebraic_complements,
                                   &transposed_temp_algebraic_complements);
      }
      if (!error_code) {
        error_code = s21_mult_number(&transposed_temp_algebraic_complements,
                                     1 / det, result);
      }
      s21_remove_matrix(&temp_algebraic_complements);
      s21_remove_matrix(&transposed_temp_algebraic_complements);
    }
  } else {
    error_code = 2;
  }

  return error_code;
}