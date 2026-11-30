#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>

#include "term.h"

#define FOOTER_HEIGHT 2

const char* BG_WHITE = "\033[47m";
const char* BLACK    = "\033[0;30m";
const char *RESET    = "\033[0m";


static struct termios saved;
static struct termios terminal;

static size_t X = 1, Y = 1;
static size_t MAX_X = 1, MAX_Y = 1;

int term_read(char* buffer) {
    if (!buffer) return -1;

    ssize_t bytes = -1;
    bytes = read(STDIN_FILENO, buffer, 3);
    if (bytes == -1) {
        perror("read");
        return -1;
    }
    fsync(STDIN_FILENO);

    return 0;
}

int term_write(const char* buffer, size_t bytes) {
    if (!buffer) return -1;

    if (write(STDOUT_FILENO, buffer, bytes) == -1) {
        perror("write");
        return -1;
    }
    fsync(STDOUT_FILENO);

    return 0;
}

int term_update_bounds(size_t* max_x, size_t* max_y) {
    if (!max_x || !max_y) return -1;

    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    *max_x = w.ws_row;
    *max_y = w.ws_col;

    return 0;
}

int term_clear() {
    // Вариант через символ
    // char buffer[8] = {0};
    // int total = sprintf(buffer, "\x1b[2J");

    // if (total < 0) 
    //     return -1;

    // if (term_write(buffer, strlen(buffer)) != 0)
    //     return -1;
    // Вариант через system
    if (system("clear") != 0) return -1;
    return 0;
}

int term_to_raw() {
    if (tcgetattr(STDIN_FILENO, &saved) != 0) {
        perror("tcgetattr");
        return -1;
    }
    if (tcgetattr(STDIN_FILENO, &terminal) != 0) {
        perror("tcgetattr");
        return -1;
    }

    terminal.c_lflag &= ~(ICANON | ECHO | IEXTEN | ISIG);
    terminal.c_iflag &= ~(IXON | ICRNL);
    terminal.c_oflag &= ~OPOST;
    terminal.c_cc[VMIN] = 1;
    terminal.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &terminal) != 0) {
        perror("tcsetattr");
        return -1;
    }

    if (term_update_bounds(&MAX_X, &MAX_Y) != 0) {
        perror("update bounds");
        return -1;
    }

    return 0;
}

int term_quit_raw() {
    term_clear();
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved) != 0) {
        perror("tcsetattr");
        return -1;
    }
    return 0;
}

int term_print_esc(const char* esc) {
    if (term_write(esc, strlen(esc)) != 0)
        return -1;

    return 0;
}

int term_set_pos(size_t row, size_t col) {
    char buffer[16] = {0};
    int total = sprintf(buffer, "\x1b[%zu;%zuH", row, col);

    if (total < 0)
        return -1;

    if (term_write(buffer, strlen(buffer)) != 0)
        return -1;

    X = row;
    Y = col;

    return 0;
}

int term_up() {
    if (X > 1)
        if (term_set_pos(X-1, Y) != 0) return -1;
    return 0;
}

int term_down() {
    if (X < MAX_X - FOOTER_HEIGHT)
        if (term_set_pos(X+1, Y) != 0) return -1;
    return 0;
}

int term_left() {
    if (Y < MAX_Y)
        if (term_set_pos(X, Y+1) != 0) return -1;
    return 0;
}

int term_right() {
    if (Y > 1)
        if (term_set_pos(X, Y-1) != 0) return -1;
    return 0;
}

int term_save() {
    return 0;
}

int term_copy() {
    return 0;
}

int term_draw_at(size_t x, size_t y, char* buffer) {
    term_set_pos(x, y);
    term_write(buffer, 1);

    return 0;
}

int term_draw_footer() {
    if (term_print_esc(BLACK) != 0) return -1;
    if (term_print_esc(BG_WHITE) != 0) return -1;

    term_set_pos(MAX_X - FOOTER_HEIGHT + 1, 1);
    char buffer[1] = {' '};
    for (size_t y = 1; y < MAX_Y; y++) {
        term_draw_at(MAX_X-FOOTER_HEIGHT+1, y, buffer);
    }
    for (size_t y = 1; y < MAX_Y; y++) {
        term_draw_at(MAX_X-FOOTER_HEIGHT+2, y, buffer);
    }

    if (term_print_esc(RESET) != 0) return -1;

    return 0;
}

int term_hide_footer() {
    term_set_pos(MAX_X - FOOTER_HEIGHT + 1, 1);
    char buffer[1] = {' '};
    for (size_t y = 1; y < MAX_Y; y++) {
        term_draw_at(MAX_X-FOOTER_HEIGHT+1, y, buffer);
    }
    for (size_t y = 1; y < MAX_Y; y++) {
        term_draw_at(MAX_X-FOOTER_HEIGHT+2, y, buffer);
    }

    return 0;
}

int term_render() {
    size_t new_x;
    size_t new_y;
    term_update_bounds(&new_x, &new_y);

    if (MAX_X != new_x || MAX_Y != new_y) {
        term_hide_footer();
        MAX_X = new_x;
        MAX_Y = new_y;
        term_draw_footer();
    }

    return 0;
}