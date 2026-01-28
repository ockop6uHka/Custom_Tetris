#include <stdlib.h>

int** create_matrix(int rows, int cols) {
  int** matrix = (int**)calloc(rows, sizeof(int*));
  for (int i = 0; i < rows; i++) matrix[i] = (int*)calloc(cols, sizeof(int));
  return matrix;
}

void free_matrix(int** matrix, int rows) {
  if (matrix) {
    for (int i = 0; i < rows; i++) free(matrix[i]);
    free(matrix);
  }
}