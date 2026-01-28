#ifndef MATRIX_UTILS_H
#define MATRIX_UTILS_H

#include <stdlib.h>

int** create_matrix(int rows, int cols);
void free_matrix(int** matrix, int rows);

#endif