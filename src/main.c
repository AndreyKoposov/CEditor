#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

#include "terminal.h"

#define CTRL_Q 0x11
#define CTRL_C 0x03
#define CTRL_S 0x13


void sig_handler(int signum) {
    (void)signum;
    term_quit_raw();
}

int main(void) {
    // Регистрируем atexit
    if (atexit(term_quit_raw) != 0) 
        return -1;
    // Устанавлиаем обработчик сигналов для корректного выхода из raw mode
    struct sigaction sa = {0};
    sa.sa_handler = sig_handler;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGSEGV, &sa, NULL) != 0 ||
        sigaction(SIGABRT, &sa, NULL) != 0 ||
        sigaction(SIGTERM, &sa, NULL) != 0) {
        perror("Signal handler setup error");
        return -1;
    }
    // Переход в raw mode
    if (term_to_raw() == -1) {
        perror("raw mode");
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
        if (buffer[0] == CTRL_Q) {
            term_quit_raw();
            return 0;
        }
        // Copy
        if (buffer[0] == CTRL_C) {
            if (term_copy() != 0)
                continue;
            continue;
        }
        // Save
        if (buffer[0] == CTRL_S) {
            if (term_save() != 0)
                continue;
            continue;
        }
        // Вывод символа в терминал
        // term_write(buffer, 1);
    }
}