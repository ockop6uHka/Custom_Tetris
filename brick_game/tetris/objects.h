#ifndef OBJECTS_H
#define OBJECTS_H

#include <stdbool.h>

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action,
  NOSIG
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
  int game_over;
} GameInfo_t;

typedef struct {
  int x, y;
  int **shape;
  int type;
} Figure_t;

#endif