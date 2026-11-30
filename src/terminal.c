#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "term.h"


static struct termios saved;
static struct termios terminal;

int term_create() {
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

    return 0;
}

int term_clear() {
    if (system("clear") == -1)
        return -1;
    return 0;
}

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

int term_write(char* buffer, size_t bytes) {
    if (!buffer) return -1;

    if (write(STDOUT_FILENO, buffer, bytes) == -1) {
        perror("write");
        return -1;
    }
    fsync(STDOUT_FILENO);
    return 0;
}

int term_set_pos(size_t row, size_t col) {
    char buffer[16] = {0};
    sprintf(buffer, "\x1b[%zu;%zuH", row, col);

    term_write(buffer, strlen(buffer));

    return 0;
}

int term_save() {
    return 0;
}

int term_copy() {
    return 0;
}

int term_quit() {
    term_clear();
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved) != 0) {
        perror("tcsetattr");
        return -1;
    }
    return 0;
}