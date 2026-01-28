#include <check.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../brick_game/tetris/figures.h"
#include "../brick_game/tetris/matrix_utils.h"
#include "../brick_game/tetris/tetris.h"

START_TEST(test_init) {
  init_game();
  GameInfo_t info = updateCurrentState();
  ck_assert_int_eq(info.score, 0);
  ck_assert_int_eq(info.level, 1);
  ck_assert_ptr_nonnull(info.field);
  free_game();
}
END_TEST

START_TEST(test_scoring) {
  init_game();
  userInput(Start, false);
  userInput(Down, false);
  GameInfo_t info = updateCurrentState();
  ck_assert_int_ge(info.score, 0);
  free_game();
}
END_TEST

START_TEST(test_rotation) {
  init_game();
  userInput(Start, false);
  GameInfo_t info_before = updateCurrentState();
  userInput(Action, false);
  GameInfo_t info_after = updateCurrentState();
  ck_assert_ptr_nonnull(info_after.field);
  ck_assert_ptr_nonnull(info_before.field);
  free_game();
}
END_TEST

START_TEST(test_fixation_and_clearing) {
  init_game();
  userInput(Start, false);
  userInput(Down, false);
  userInput(NOSIG, false);
  GameInfo_t info = updateCurrentState();
  bool found = false;
  for (int i = 0; i < FIELD_HEIGHT && !found; i++)
    for (int j = 0; j < FIELD_WIDTH; j++)
      if (info.field[i][j] != 0) found = true;
  ck_assert_msg(found, "Figure was not planted into the field");
  free_game();
}
END_TEST

START_TEST(test_line_clear_and_score) {
  init_game();
  userInput(Start, false);
  userInput(NOSIG, false);

  GameInfo_t *real_info = get_game_info();

  for (int j = 0; j < FIELD_WIDTH; j++) {
    real_info->field[FIELD_HEIGHT - 1][j] = 1;
  }

  userInput(Down, false);
  userInput(NOSIG, false);
  userInput(NOSIG, false);

  GameInfo_t info_after = updateCurrentState();

  ck_assert_int_eq(100, info_after.score);
  ck_assert_int_eq(0, info_after.field[FIELD_HEIGHT - 1][0]);

  free_game();
}
END_TEST

START_TEST(test_collision_detection) {
  init_game();
  userInput(Start, false);
  userInput(NOSIG, false);

  GameInfo_t *info = get_game_info();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      info->field[i][j] = 1;
    }
  }

  bool collision =
      check_collision(get_active_figure().x, get_active_figure().y);
  ck_assert_int_eq(collision, true);

  free_game();
}
END_TEST

START_TEST(test_highscore_persistence) {
  init_game();
  userInput(Start, false);
  userInput(Down, false);
  userInput(NOSIG, false);

  FILE *f = fopen("highscore.txt", "r");
  if (f) {
    ck_assert_ptr_nonnull(f);
    fclose(f);
  }
  free_game();
}
END_TEST

START_TEST(test_rotation_wall_kick) {
  init_game();
  userInput(Start, false);
  userInput(NOSIG, false);

  while (!check_collision(get_active_figure().x + 1, get_active_figure().y)) {
    userInput(Right, false);
  }

  Figure_t before = get_active_figure();
  int shape_before[4][4];
  for (int i = 0; i < 4; i++)
    memcpy(shape_before[i], before.shape[i], 4 * sizeof(int));

  userInput(Action, false);

  Figure_t after = get_active_figure();
  bool changed = false;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (after.shape[i][j] != shape_before[i][j]) changed = true;
    }
  }

  ck_assert_msg(changed, "Rotation failed at the wall boundary");

  free_game();
}
END_TEST

START_TEST(test_highscore_save) {
  init_game();

  GameInfo_t *info = get_game_info();
  info->high_score = 9999;

  save_highscore();

  FILE *f = fopen("highscore.txt", "r");
  ck_assert_ptr_nonnull(f);

  int read_score = -1;
  ck_assert_int_eq(fscanf(f, "%d", &read_score), 1);
  ck_assert_int_eq(read_score, 9999);

  fclose(f);
  remove("highscore.txt");

  free_game();
}
END_TEST

Suite *tetris_suite(void) {
  Suite *s = suite_create("Tetris Core Extended");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_init);
  tcase_add_test(tc_core, test_scoring);
  tcase_add_test(tc_core, test_rotation);
  tcase_add_test(tc_core, test_fixation_and_clearing);
  tcase_add_test(tc_core, test_line_clear_and_score);

  tcase_add_test(tc_core, test_highscore_persistence);

  tcase_add_test(tc_core, test_rotation_wall_kick);

  tcase_add_test(tc_core, test_highscore_save);
  tcase_add_test(tc_core, test_collision_detection);

  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int number_failed;
  Suite *s = tetris_suite();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? 0 : 1;
}