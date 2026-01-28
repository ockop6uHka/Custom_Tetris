#ifndef TETRIS_H
#define TETRIS_H

#include "defines.h"
#include "objects.h"

void init_game(void);
void free_game(void);
void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState(void);

GameInfo_t *get_game_info(void);
Figure_t get_active_figure(void);
int get_game_state(void);

bool check_collision(int next_x, int next_y);
void save_highscore(void);

#endif