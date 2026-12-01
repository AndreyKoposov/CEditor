#define _XOPEN_SOURCE 700

#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

#include "terminal.h"
#include "core.h"

#define CTRL_Q 0x11
#define CTRL_C 0x03
#define CTRL_S 0x13


void sig_handler(int signum) {
    term_quit_raw();
    _exit(128 + signum);
}

int main(int argc, char* argv[]) {
    // Проверка аргументов
    if (argc != 2) {
        printf("Usage: ceditor <filename>");
        return -1;
    }
    // Загружаем файл
    if (core_load(argv[1]) != 0)
        return -1;
    printf("\n\n%s\n", get_line(0));
    return 0;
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
        return -1;
    }
    // Переход в raw mode
    if (term_to_raw() == -1)
        return -1;
    // Очистка консоли
    if (term_clear() == -1)
        return -1;
    // Главный цикл
    char buffer[3] = {0};
    while (1) {
        // Чтение первого байта
        if (term_read(buffer, 1) != 0) break;
        // Отрисовка кадра
        term_render();
        // Escape
        if (buffer[0] == '\x1b') {
            // Читаем следующие 2 байта
            if (term_read(buffer+1, 2) != 0) 
                continue;
            // Проверяем, является ли это esc последовательностью
            if (buffer[1] != '[')
                continue;
            // Обработка esc последовательности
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
            term_clear();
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
    }
}