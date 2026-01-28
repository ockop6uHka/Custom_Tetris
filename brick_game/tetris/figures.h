#ifndef FIGURES_H
#define FIGURES_H

#include "defines.h"
#include "objects.h"

const int (*get_tetromino_template(int type))[4];

void init_figure(Figure_t *fig);

void set_figure_type(Figure_t *fig, int type);

void rotate_matrix(Figure_t *fig);

#endif