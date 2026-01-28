#ifndef FRONTEND_H
#define FRONTEND_H

#include <ncurses.h>

#include "../../brick_game/tetris/tetris.h"

void init_gui();
void draw_gui(GameInfo_t info, int state);
UserAction_t get_user_action(int ch);

#endif