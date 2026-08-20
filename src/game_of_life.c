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

int main() {
    game_loop();
    return 0;
}

void game_loop() {
    char field[HEIGHT][WIDTH];
    int running = 1;
    int delay = 5;

    init_field(field);
    if (graphics() != 0) printf("Error");
    while (running) {
        draw(field, delay);

        int key = getch();
        if (key == ' ') {
            running = 0;
        } else {
            delay = change_delay(key, delay);
            napms(delay * 10);
            update_field(field);
        }
    }
    endwin();
}

void init_field(char field[HEIGHT][WIDTH]) {
    int y = 0, x = 0;

    while (y < HEIGHT) {
        char c = getchar();
        if (c == '0' || c == '1') {
            if (c == '1')
                field[y][x] = '0';
            else
                field[y][x] = ' ';
            x++;
            if (x == WIDTH) {
                x = 0;
                y++;
            }
        }
    }
}

int graphics(void) {
    if (freopen("/dev/tty", "r", stdin) == NULL) return -1;

    initscr();
    curs_set(0);
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    return 0;
}

void draw(char field[HEIGHT][WIDTH], int delay) {
    // clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, field[y][x]);
        }
    }
    mvprintw(HEIGHT + 1, 0, "Speed: %d  (A - faster, Z - slower, Space - exit)", MAX_DELAY - delay + 1);
    refresh();
}

int count_neighbors(const char field[HEIGHT][WIDTH], int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int ny = (y + dy + HEIGHT) % HEIGHT;
            int nx = (x + dx + WIDTH) % WIDTH;

            if ((dy != 0 || dx != 0) && field[ny][nx] == '0') count++;
        }
    }
    return count;
}

void update_field(char field[HEIGHT][WIDTH]) {
    char new_field[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int n = count_neighbors(field, y, x);

            if (field[y][x] == '0' && (n == 2 || n == 3))
                new_field[y][x] = '0';
            else if (field[y][x] == ' ' && n == 3)
                new_field[y][x] = '0';
            else
                new_field[y][x] = ' ';
        }
    }

    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++) field[y][x] = new_field[y][x];
}

int change_delay(int key, int delay) {
    if ((key == 'a' || key == 'A') && delay > MIN_DELAY)
        delay--;
    else if ((key == 'z' || key == 'Z') && delay < MAX_DELAY)
        delay++;
    return delay;
}
