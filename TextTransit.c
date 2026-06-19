#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>

#define ROWS 15
#define COLS 31

void find_runner(int *runner, char map[][COLS]);
void refresh_map(char map[][COLS]);
bool move_runner(int *runner, char map[][COLS]);
bool _path_check(int *runner, char map[][COLS], char *found_exit, int dir);
void _change_position(int *runner, char map[][COLS], int dir);

int _generate_random(int max);

int main(void) 
{
  int runner[2];
  bool found_exit = false;
  char map[ROWS][COLS] = {
    "##############################",
    "# @ #          #      #      #",
    "### ## ####### ######## ######",
    "#      #     #        #      #",
    "############ ######## ###### #",
    "#      #                     #",
    "# ###### ###### ### ######## #",
    "#        #      # #       #  #",
    "###### ################## # ##",
    "# #         #                #",
    "# # ######### ################",
    "#     #    #  #         ##   #",
    "##### ###### #### # ### ## ###",
    "#                 #         0#",
    "##############################",
  };
  
  find_runner(runner, map);
  do {
    usleep(50000);
    refresh_map(map);
  }while (move_runner(runner, map));

  printf("\033[2J\033[H");
  printf("The runner escaped!\n");
  return 0;
}

void find_runner(int *runner, char map[][COLS])
{
  for (int i = 0; i < ROWS; i++)
    for (int j = 0; j < COLS; j++)
        if (map[i][j] == '@') { runner[0] = i; runner[1] = j; }
}

void refresh_map(char map[][COLS])
{
  printf("\033[2J\033[H");
  for (int i = 0; i < ROWS; i++)
    printf("%s\n", map[i]);
}

bool move_runner(int *runner, char map[][COLS])
{
  static bool walking[4] = {false};
  bool tried[4] = {false};
  char found_exit = false;
  int random;

  for (int i = 0; i < 4; i++)
    if (walking[i]) {
      if (_path_check(runner, map, &found_exit, i)) {
        _change_position(runner, map, i);
        return true;
      } else if (found_exit) {
        return false;
      }
      walking[i] = false;
    }

  // THIS SECTION WILL ONLY HAPPEN WHEN AGENT IS NOT WALKING ANYMORE.

  for (;;) {
    if (tried[random = _generate_random(4)])
      continue;
    tried[random] = true;
    if (_path_check(runner, map, &found_exit, random)) {
      walking[random] = true;
      return move_runner(runner, map);
    }
  }
}

// 0 = UP
// 1 = RIGHT
// 2 = DOWN
// 3 = LEFT
bool _path_check(int *runner, char map[][COLS], char *found_exit, int dir)
{
  switch (dir) {
  case 0:
    if (map[runner[0] - 1][runner[1]] == ' ')
      return true;
    if (map[runner[0] - 1][runner[1]] == '0')
      *found_exit = true;
    break;
  case 1:
    if (map[runner[0]][runner[1] + 1] == ' ')
      return true;
    if (map[runner[0]][runner[1] + 1] == '0')
      *found_exit = true;
    break;
  case 2:
    if (map[runner[0] + 1][runner[1]] == ' ')
      return true;
    if (map[runner[0] + 1][runner[1]] == '0')
      *found_exit = true;
    break;
  case 3:
    if (map[runner[0]][runner[1] - 1] == ' ')
      return true;
    if (map[runner[0]][runner[1] - 1] == '0')
      *found_exit = true;
    break;
  }
  return false;
}

void _change_position(int *runner, char map[][COLS], int dir)
{
  map[runner[0]][runner[1]] = ' ';
  switch (dir) {
  case 0:
    runner[0] -= 1;
    break;
  case 1:
    runner[1] += 1;
    break;
  case 2:
    runner[0] += 1;
    break;
  case 3:
    runner[1] -= 1;
    break;
  }
  map[runner[0]][runner[1]] = '@';
}

int _generate_random(int max)
{
  int big;
  FILE *urandom = fopen("/dev/urandom", "r");
  fread(&big, sizeof(int), 1, urandom);
  if (max == 0) return 0; //avoid division by 0.
  return big > 0 ? big % max : -(big % max);
}
