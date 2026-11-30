#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>

#include "terminal.h"

#define FOOTER_HEIGHT 1


static struct termios saved;
static struct termios raw_term;

static size_t X = 1, Y = 1;
static size_t MAX_X = 1, MAX_Y = 1;

// I/O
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

// Functions
int term_save() {
    return 0;
}

int term_copy() {
    return 0;
}

// Graphics
int term_update_bounds(size_t* max_x, size_t* max_y) {
    if (!max_x || !max_y) return -1;

    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    *max_x = w.ws_col;
    *max_y = w.ws_row;

    return 0;
}

int term_clear() {
    if (system("clear") != 0) return -1;
    return 0;
}

int term_set_pos(size_t col, size_t row) {
    char buffer[16] = {0};
    int total = sprintf(buffer, "\x1b[%zu;%zuH", row, col);
    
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
    if (tcgetattr(STDIN_FILENO, &saved) != 0) {
        perror("tcgetattr");
        return -1;
    }
    if (tcgetattr(STDIN_FILENO, &raw_term) != 0) {
        perror("tcgetattr");
        return -1;
    }

    raw_term.c_lflag &= ~(ICANON | ECHO | IEXTEN | ISIG);
    raw_term.c_iflag &= ~(IXON | ICRNL);
    raw_term.c_oflag &= ~OPOST;
    raw_term.c_cc[VMIN] = 1;
    raw_term.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_term) != 0) {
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
    if (X > 1)
    if (term_set_pos(X-1, Y) != 0) return -1;
    return 0;
}

int term_right() {
    if (X < MAX_X)
    if (term_set_pos(X+1, Y) != 0) return -1;
    return 0;
}