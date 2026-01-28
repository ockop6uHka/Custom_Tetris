#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "figures.h"
#include "matrix_utils.h"
#include "tetris.h"

#define HIGHSCORE_FILE "highscore.txt"

typedef struct {
  GameInfo_t info;
  GameState_t state;
  Figure_t active;
  Figure_t next_fig;
} Game_t;

static Game_t game;

static void plant_figure();
static int erase_lines();
static void update_score(int lines);
static void load_highscore();
static void spawn_new_figure();

void init_game() {
  srand(time(NULL));
  game.info.field = create_matrix(FIELD_HEIGHT, FIELD_WIDTH);
  game.info.next = create_matrix(4, 4);
  game.active.shape = create_matrix(4, 4);
  game.next_fig.shape = create_matrix(4, 4);

  game.info.score = 0;
  game.info.level = 1;
  game.info.pause = 0;
  game.info.game_over = 0;
  game.state = STATE_START;

  load_highscore();

  set_figure_type(&game.next_fig, rand() % 7);

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      game.info.next[i][j] =
          game.next_fig.shape[i][j] ? (game.next_fig.type + 1) : 0;
    }
  }
}

void free_game() {
  free_matrix(game.info.field, FIELD_HEIGHT);
  free_matrix(game.info.next, 4);
  free_matrix(game.active.shape, 4);
  free_matrix(game.next_fig.shape, 4);
}

GameInfo_t updateCurrentState() {
  static int **temp_field = NULL;
  if (!temp_field) temp_field = create_matrix(FIELD_HEIGHT, FIELD_WIDTH);

  for (int i = 0; i < FIELD_HEIGHT; i++)
    memcpy(temp_field[i], game.info.field[i], FIELD_WIDTH * sizeof(int));

  if (game.state == STATE_MOVING || game.state == STATE_PAUSE ||
      game.state == STATE_ATTACHING) {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (game.active.shape[i][j]) {
          int y = game.active.y + i;
          int x = game.active.x + j;
          if (y >= 0 && y < FIELD_HEIGHT && x >= 0 && x < FIELD_WIDTH)
            temp_field[y][x] = game.active.type + 1;
        }
      }
    }
  }
  game.info.game_over = (game.state == STATE_GAMEOVER);

  GameInfo_t visual_state = game.info;
  visual_state.field = temp_field;
  return visual_state;
}

static void handle_start(UserAction_t action) {
  if (action == Start) game.state = STATE_SPAWN;
}

static void handle_spawn() {
  spawn_new_figure();
  if (check_collision(game.active.x, game.active.y)) {
    game.state = STATE_GAMEOVER;
    save_highscore();
  } else {
    game.state = STATE_MOVING;
  }
}

static void handle_moving(UserAction_t action) {
  if (action == Left && !check_collision(game.active.x - 1, game.active.y))
    game.active.x--;
  else if (action == Right &&
           !check_collision(game.active.x + 1, game.active.y))
    game.active.x++;
  else if (action == Action) {
    rotate_matrix(&game.active);
    if (check_collision(game.active.x, game.active.y)) {
      if (!check_collision(game.active.x + 1, game.active.y))
        game.active.x++;
      else if (!check_collision(game.active.x - 1, game.active.y))
        game.active.x--;
      else
        for (int i = 0; i < 3; i++) rotate_matrix(&game.active);
    }
  } else if (action == Down) {
    while (!check_collision(game.active.x, game.active.y + 1)) game.active.y++;
    game.state = STATE_ATTACHING;
  } else if (action == NOSIG) {
    if (!check_collision(game.active.x, game.active.y + 1)) {
      game.active.y++;
    } else {
      game.state = STATE_ATTACHING;
    }
  }
}

static void handle_attaching() {
  plant_figure();
  update_score(erase_lines());
  game.state = STATE_SPAWN;
}

static void handle_gameover(UserAction_t action) {
  if (action == Start) {
    for (int i = 0; i < FIELD_HEIGHT; i++)
      memset(game.info.field[i], 0, FIELD_WIDTH * sizeof(int));

    game.info.score = 0;
    game.info.level = 1;
    game.info.game_over = 0;

    set_figure_type(&game.next_fig, rand() % 7);

    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        game.info.next[i][j] =
            game.next_fig.shape[i][j] ? (game.next_fig.type + 1) : 0;
      }
    }

    game.state = STATE_SPAWN;
  }
}

void userInput(UserAction_t action, bool hold) {
  (void)hold;
  if (action == Terminate) game.state = STATE_EXIT;

  if (action == Pause &&
      (game.state == STATE_MOVING || game.state == STATE_PAUSE)) {
    game.info.pause = !game.info.pause;
    game.state = game.info.pause ? STATE_PAUSE : STATE_MOVING;
  }
  if (game.info.pause && action != Pause) return;

  switch (game.state) {
    case STATE_START:
      handle_start(action);
      break;
    case STATE_SPAWN:
      handle_spawn();
      break;
    case STATE_MOVING:
      handle_moving(action);
      break;
    case STATE_ATTACHING:
      handle_attaching();
      break;
    case STATE_GAMEOVER:
      handle_gameover(action);
      break;
    default:
      break;
  }
}

static void spawn_new_figure() {
  game.active.x = FIELD_WIDTH / 2 - 2;
  game.active.y = 0;

  set_figure_type(&game.active, game.next_fig.type);

  int new_type = rand() % 7;
  if (new_type == game.active.type) new_type = rand() % 7;

  set_figure_type(&game.next_fig, new_type);

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      game.info.next[i][j] =
          game.next_fig.shape[i][j] ? (game.next_fig.type + 1) : 0;
    }
  }
}

bool check_collision(int next_x, int next_y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (game.active.shape[i][j]) {
        int fx = next_x + j;
        int fy = next_y + i;
        if (fx < 0 || fx >= FIELD_WIDTH || fy >= FIELD_HEIGHT) return true;
        if (fy >= 0 && game.info.field[fy][fx]) return true;
      }
    }
  }
  return false;
}

static void plant_figure() {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (game.active.shape[i][j]) {
        int fy = game.active.y + i;
        int fx = game.active.x + j;
        if (fy >= 0 && fy < FIELD_HEIGHT && fx >= 0 && fx < FIELD_WIDTH)
          game.info.field[fy][fx] = game.active.type + 1;
      }
    }
  }
}

static int erase_lines() {
  int lines_count = 0;
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    bool full = true;
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (!game.info.field[i][j]) {
        full = false;
        break;
      }
    }
    if (full) {
      lines_count++;
      for (int k = i; k > 0; k--)
        memcpy(game.info.field[k], game.info.field[k - 1],
               FIELD_WIDTH * sizeof(int));
      memset(game.info.field[0], 0, FIELD_WIDTH * sizeof(int));
    }
  }
  return lines_count;
}

static void update_score(int lines) {
  static const int scores[] = {0, 100, 300, 700, 1500};
  if (lines > 0 && lines <= 4) {
    game.info.score += scores[lines];
    if (game.info.score > game.info.high_score) {
      game.info.high_score = game.info.score;
      save_highscore();
    }
    game.info.level = (game.info.score / 600) + 1;
    if (game.info.level > 10) game.info.level = 10;
  }
}

static void load_highscore() {
  FILE *f = fopen(HIGHSCORE_FILE, "r");
  if (f) {
    if (fscanf(f, "%d", &game.info.high_score) != 1) game.info.high_score = 0;
    fclose(f);
  }
}

void save_highscore() {
  FILE *f = fopen(HIGHSCORE_FILE, "w");
  if (f) {
    fprintf(f, "%d", game.info.high_score);
    fclose(f);
  }
}

int get_game_state() { return (int)game.state; }

GameInfo_t *get_game_info(void) { return &game.info; }

Figure_t get_active_figure(void) { return game.active; }