#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <stdbool.h>
#include <errno.h>

#include "cstructsv2/structs/vector.h"
#include "terminal.h"
#include "core.h"

#define FOOTER_HEIGHT 1
#define SIDEBAR_WIDTH 2

#define DEFAULT_X 80
#define DEFAULT_Y 24


static struct termios saved;
static struct termios raw_term;

static size_t X = 3, Y = 1;
static size_t MAX_X = DEFAULT_X, MAX_Y = DEFAULT_Y;

static bool raw_active = false;

// I/O
int term_read(char* buffer, ssize_t bytes) {
    if (!buffer || bytes == 0) return -1;

    ssize_t got = -1;
    ssize_t total = 0;
    do {
        got = read(STDIN_FILENO, buffer+total, bytes-total);
        if (got == 0) 
            return -1;
        if (got > 0)
            total += got;
        if (got == -1 && errno != EINTR)
            return -1;
    } while (total < bytes);

    return 0;
}

int term_write(const char* buffer, ssize_t bytes) {
    if (!buffer || bytes == 0) return -1;

    ssize_t got = -1;
    ssize_t total = 0;
    do {
        got = write(STDOUT_FILENO, buffer+total, bytes-total);
        if (got == 0) 
            return -1;
        if (got > 0)
            total += got;
        if (got == -1 && errno != EINTR)
            return -1;
    } while (total < bytes);

    return 0;
}

// Functions
int term_save() {
    return 0;
}

int term_copy() {
    return 0;
}

// Graphics
int term_draw_line(const char* line, size_t num) {
    char buffer[5];
    int total = snprintf(buffer, 5, "%zu", num);
    term_set_pos(1, num+1);
    term_write(buffer, total);

    term_set_pos(1 + SIDEBAR_WIDTH, num+1);
    term_write(line, strlen(line));

    return 0;
}

int term_update_bounds(size_t* max_x, size_t* max_y) {
    if (!max_x || !max_y) return -1;

    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) != 0 || w.ws_col == 0 || w.ws_row == 0) {
        *max_x = DEFAULT_X;
        *max_y = DEFAULT_Y;
        return 0;
    }
    *max_x = w.ws_col;
    *max_y = w.ws_row;

    return 0;
}

int term_set_pos(size_t col, size_t row) {
    char buffer[16] = {0};
    int total = snprintf(buffer, 16, "\x1b[%zu;%zuH", row, col);

    if (total < 0)
        return -1;
    
    if (term_write(buffer, strlen(buffer)) != 0)
        return -1;
    
    X = col;
    Y = row;
    
    return 0;
}

int term_draw_at(size_t x, size_t y, char* buffer) {
    term_set_pos(x, y);
    term_write(buffer, 1);
    
    return 0;
}

int term_print_esc(const char* esc) {
    if (term_write(esc, strlen(esc)) != 0)
        return -1;

    return 0;
}

int term_clear() {
    if (term_print_esc("\x1b[2J\x1b[H") != 0)
        return -1;
    return 0;
}

int term_render() {
    size_t new_x;
    size_t new_y;

    term_update_bounds(&new_x, &new_y);
    
    if (MAX_X != new_x || MAX_Y != new_y) {
        MAX_X = new_x;
        MAX_Y = new_y;
    }
    
    return 0;
}

// Raw mode controller
int term_to_raw() {
    if (raw_active) return 0;

    if (tcgetattr(STDIN_FILENO, &saved) != 0) {
        return -1;
    }
    if (tcgetattr(STDIN_FILENO, &raw_term) != 0) {
        return -1;
    }

    raw_term.c_lflag &= ~(ICANON | ECHO | IEXTEN | ISIG);
    raw_term.c_iflag &= ~(IXON | ICRNL);
    raw_term.c_oflag &= ~OPOST;
    raw_term.c_cc[VMIN] = 1;
    raw_term.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_term) != 0) {
        return -1;
    }

    term_update_bounds(&MAX_X, &MAX_Y);
    raw_active = true;
    term_set_pos(X, Y);

    for (int i = 0; i < total_lines(); i++) {
        char* line = get_line(i);
        term_draw_line(line, i);
    }

    return 0;
}

void term_quit_raw() {
    if (raw_active) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved);
        raw_active = false;
    }
}

// Navigation
int term_up() {
    if (Y > 1)
    if (term_set_pos(X, Y-1) != 0) return -1;
    return 0;
}

int term_down() {
    if (Y < MAX_Y - FOOTER_HEIGHT)
    if (term_set_pos(X, Y+1) != 0) return -1;
    return 0;
}

int term_left() {
    if (X > 1 + SIDEBAR_WIDTH)
    if (term_set_pos(X-1, Y) != 0) return -1;
    return 0;
}

int term_right() {
    if (X < MAX_X)
    if (term_set_pos(X+1, Y) != 0) return -1;
    return 0;
}