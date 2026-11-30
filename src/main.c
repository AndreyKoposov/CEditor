#include <stdlib.h>
#include <stdio.h>
#include <signal.h>

#include "terminal.h"


void sigsegv_handler(int signum) {
    term_quit();
    exit(signum);
}

void sigterm_handler(int signum) {
    term_quit();
    exit(signum);
}

void sigabrt_handler(int signum) {
    term_quit();
    exit(signum);
}

int main(void) {
    signal(SIGSEGV, sigsegv_handler);
    signal(SIGTERM, sigterm_handler);
    signal(SIGABRT, sigabrt_handler);

    if (term_create() == -1) {
        perror("create");
        return -1;
    }

    if (term_clear() == -1) {
        perror("clear");
        return -1;
    }

    term_set_pos(6, 6);

    char buffer[3] = {0};
    while (1) {
        term_read(buffer);

        // Escape
        if (buffer[0] == '\x1b') {
            // TODO
        }
        // Quit
        if (buffer[0] == 0x11) {
            if (term_quit() != 0)
                return -1;
            else
                return 0;
        }
        // Copy
        if (buffer[0] == 0x03) {
            if (term_copy() != 0)
                continue;
        }
        // Save
        if (buffer[0] == 0x13) {
            if (term_save() != 0)
                continue;
        }
        term_write(buffer, 1);
    }

    return 0;
}