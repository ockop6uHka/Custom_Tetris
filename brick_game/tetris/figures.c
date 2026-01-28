#include <stdlib.h>

#include "objects.h"

extern const int tetrominoes[7][4][4][4];

const int TETROMINOES[7][4][4] = {
    {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};

void set_figure_type(Figure_t *fig, int type) {
  fig->type = type;
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) fig->shape[i][j] = TETROMINOES[type][i][j];
}

void rotate_matrix(Figure_t *fig) {
  int temp[4][4];
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) temp[j][3 - i] = fig->shape[i][j];

  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) fig->shape[i][j] = temp[i][j];
}