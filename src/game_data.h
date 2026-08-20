#include <ncurses.h>
#include <stdio.h>

#define WIDTH 80
#define HEIGHT 25

#define MIN_DELAY 1
#define MAX_DELAY 20

void game_loop();
void draw(char field[HEIGHT][WIDTH], int delay);
void init_field(char field[HEIGHT][WIDTH]);
int graphics(void);
void draw_field(char field[HEIGHT][WIDTH], int delay);
int count_neighbors(const char field[HEIGHT][WIDTH], int y, int x);
void update_field(char field[HEIGHT][WIDTH]);
int change_delay(int key, int delay);