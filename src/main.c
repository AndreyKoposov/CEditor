#include <stdlib.h>
#include <stdio.h>
#include <signal.h>

#include "terminal.h"

// Segmention fault
void sigsegv_handler(int signum) {
    if (term_quit_raw() != 0)
        exit(EXIT_FAILURE);
    exit(signum);
}
// Terminate
void sigterm_handler(int signum) {
    if (term_quit_raw() != 0)
        exit(EXIT_FAILURE);
    exit(signum);
}
// Abort
void sigabrt_handler(int signum) {
    if (term_quit_raw() != 0)
        exit(EXIT_FAILURE);
    exit(signum);
}

int main(void) {
    // Устанавлиаем обработчики сигналов для корректного выхода из raw mode
    signal(SIGSEGV, sigsegv_handler);
    signal(SIGTERM, sigterm_handler);
    signal(SIGABRT, sigabrt_handler);
    // Переход в raw mode
    if (term_to_raw() == -1) {
        perror("create");
        return -1;
    }
    // Очистка терминала
    if (term_clear() == -1) {
        perror("clear");
        return -1;
    }
    // Главный цикл
    char buffer[3] = {0};
    while (1) {
        // Чтение байтов
        if (term_read(buffer) != 0) continue;
        // Отрисовка кадра
        if (term_render() != 0) continue;
        // Escape
        if (buffer[0] == '\x1b') {
            if (buffer[1] != '[')
                continue;
            switch (buffer[2])
            {
                case 'A':
                    term_up();
                    break;
                case 'B':
                    term_down();
                    break;
                case 'C':
                    term_right();
                    break;
                case 'D':
                    term_left();
                    break;
                
                default:
                    break;
            }
            continue;
        }
        // Quit
        if (buffer[0] == 0x11) {
            if (term_quit_raw() != 0)
                return -1;
            else
                return 0;
        }
        // Copy
        if (buffer[0] == 0x03) {
            if (term_copy() != 0)
                continue;
            continue;
        }
        // Save
        if (buffer[0] == 0x13) {
            if (term_save() != 0)
                continue;
            continue;
        }
        // Вывод символа в терминал
        term_write(buffer, 1);
    }
}