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

#define FOOTER_HEIGHT 1
#define SIDEBAR_WIDTH 4

#define DEFAULT_X 80
#define DEFAULT_Y 24


static struct termios saved;
static struct termios raw_term;

static size_t X = 0, Y = 0;
static size_t MAX_X = DEFAULT_X, MAX_Y = DEFAULT_Y;

static bool raw_active = false;

size_t get_height() {
    return MAX_Y - FOOTER_HEIGHT;
}

size_t get_width() {
    return MAX_X - SIDEBAR_WIDTH;
}

// I/O
char term_next() {
    char byte[1] = {0};
    ssize_t got = 0;
    while (1) {
        got = read(STDIN_FILENO, byte, 1);
        if (got == 0) return -1;
        if (got == 1) break;
        if (got == -1) {
            if (errno == EINTR) 
                continue;
            else
                return -1;
        }
    }
    return *byte;
}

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

// Graphics
int term_update_bounds() {
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) != 0 || w.ws_col == 0 || w.ws_row == 0) {
        MAX_X = DEFAULT_X;
        MAX_Y = DEFAULT_Y;
        return 0;
    }
    MAX_X = w.ws_col;
    MAX_Y = w.ws_row;

    return 0;
}

int term_set_pos(size_t col, size_t row) {
    col += 1;
    row += 1;

    char buffer[16] = {0};
    int total = snprintf(buffer, 16, "\x1b[%zu;%zuH", row, col);

    if (total < 0)
        return -1;
    
    if (term_write(buffer, strlen(buffer)) != 0)
        return -1;
    
    X = col < MAX_X ? col : MAX_X;
    Y = row < MAX_Y ? row : MAX_Y;
    
    return 0;
}

int term_set_pos_with_offset(size_t col, size_t row) {
    term_set_pos(col + SIDEBAR_WIDTH, row);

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

    term_update_bounds();
    // Отключаем мышь
    term_print_esc("\x1b[?1000h\x1b[?1006h");
    // Переходим в новый экран
    term_print_esc("\x1b[?1049h");

    raw_active = true;

    return 0;
}

void term_quit_raw() {
    if (raw_active) {
        // Включаем мышь
        term_print_esc("\x1b[?1000l\x1b[?1006l");
        // Выходим из  экрана
        term_print_esc("\x1b[?1049l");

        tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved);
        raw_active = false;
    }
}
