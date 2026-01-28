#include "frontend.h"

void init_gui() {
  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  timeout(50);
  start_color();

  init_pair(1, COLOR_CYAN, COLOR_BLACK);
  init_pair(2, COLOR_BLUE, COLOR_BLACK);
  init_pair(3, COLOR_YELLOW, COLOR_BLACK);
  init_pair(4, COLOR_MAGENTA, COLOR_BLACK);
  init_pair(5, COLOR_GREEN, COLOR_BLACK);
  init_pair(6, COLOR_RED, COLOR_BLACK);
  init_pair(7, COLOR_WHITE, COLOR_BLACK);
  init_pair(8, COLOR_WHITE, COLOR_BLACK);
  init_pair(9, COLOR_WHITE, COLOR_RED);
}

UserAction_t get_user_action(int ch) {
  switch (ch) {
    case '\n':
    case KEY_ENTER:
      return Start;
    case 'p':
    case 'P':
      return Pause;
    case 'q':
    case 'Q':
      return Terminate;
    case KEY_LEFT:
      return Left;
    case KEY_RIGHT:
      return Right;
    case KEY_UP:
      return Action;
    case ' ':
      return Down;
    case KEY_DOWN:
      return NOSIG;
    default:
      return (UserAction_t)-1;
  }
}

static bool is_field_empty(GameInfo_t info) {
  bool empty = true;
  for (int i = 0; i < FIELD_HEIGHT && empty; i++)
    for (int j = 0; j < FIELD_WIDTH && empty; j++)
      if (info.field[i][j] > 0) empty = false;
  return empty;
}

static void draw_field(GameInfo_t info) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (info.field[i][j] > 0) {
        attron(COLOR_PAIR(info.field[i][j]));
        mvprintw(i + 1, j * 2 + 1, "[]");
        attroff(COLOR_PAIR(info.field[i][j]));
      }
    }
  }
}

void draw_gui(GameInfo_t info, int state) {
  erase();
  int sx = FIELD_WIDTH * 2 + 5;

  attron(COLOR_PAIR(8));
  for (int i = 0; i < FIELD_HEIGHT + 2; i++) {
    mvaddch(i, 0, '|');
    mvaddch(i, FIELD_WIDTH * 2 + 1, '|');
  }
  for (int j = 0; j < FIELD_WIDTH * 2 + 2; j++) {
    mvaddch(0, j, '-');
    mvaddch(FIELD_HEIGHT + 1, j, '-');
  }
  attroff(COLOR_PAIR(8));

  if (state != 0 && !info.game_over) {
    draw_field(info);
  }

  mvprintw(1, sx, "SCORE: %d", info.score);
  mvprintw(2, sx, "HIGH:  %d", info.high_score);
  mvprintw(3, sx, "LEVEL: %d", info.level);

  if (info.game_over) {
    int msg_x = 33;
    attron(COLOR_PAIR(9));

    mvprintw(FIELD_HEIGHT / 2 - 1, msg_x, "           ");
    mvprintw(FIELD_HEIGHT / 2, msg_x, " GAME OVER ");
    mvprintw(FIELD_HEIGHT / 2 + 1, msg_x, "           ");
    attroff(COLOR_PAIR(9));

    mvprintw(FIELD_HEIGHT / 2 + 3, msg_x - 3, "FINAL SCORE: %d", info.score);
    mvprintw(FIELD_HEIGHT / 2 + 5, msg_x - 4, "PRESS ENTER TO RESTART");
  } else if (state == 0 && is_field_empty(info)) {
    mvprintw(FIELD_HEIGHT / 2, 4, " T E T R I S ");
    mvprintw(FIELD_HEIGHT / 2 + 2, 1, "PRESS ENTER TO START");
  }

  mvprintw(5, sx, "NEXT:");
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (info.next[i][j] > 0) {
        attron(COLOR_PAIR(info.next[i][j]));
        mvprintw(6 + i, sx + j * 2, "[]");
        attroff(COLOR_PAIR(info.next[i][j]));
      }
    }
  }

  refresh();
}