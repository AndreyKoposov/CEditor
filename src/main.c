#define _XOPEN_SOURCE 700

#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

#include "terminal.h"
#include "core.h"

#define CTRL_Q 0x11
#define CTRL_C 0x03
#define CTRL_S 0x13
#define ENTER  '\n'


int term_draw_line(const char* line, size_t num) {
    char buffer[5];
    int total = snprintf(buffer, 5, "%zu", num);
    term_set_pos(1, num+1);
    term_write(buffer, total);

    term_set_pos(1 + 4, num+1);
    term_write(line, strlen(line));

    return 0;
}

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
    if (core_load(argv[1]) != 0) return -1;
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
    // Очистка консоли
    if (term_clear() == -1)
        return -1;
    // Переход в raw mode
    if (term_to_raw() == -1)
        return -1;

    // Временное решение отрисовки
    for (int i = 0; i < total_lines(); i++) {
        char* line = get_line(i);
        term_draw_line(line, i);
    }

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
            size_t row, col;
            switch (buffer[2])
            {
                case 'A':
                    core_move_up();
                    core_get_pos(&row, &col);
                    term_set_pos(col+1, row+1);
                    break;
                case 'B':
                    core_move_down();
                    core_get_pos(&row, &col);
                    term_set_pos(col+1, row+1);
                    break;
                case 'C':
                    core_move_right();
                    core_get_pos(&row, &col);
                    term_set_pos(col+1, row+1);
                    break;
                case 'D':
                    core_move_left();
                    core_get_pos(&row, &col);
                    term_set_pos(col+1, row+1);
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
            if (core_save() != 0)
                continue;
            continue;
        }
        // Backspace
        if (buffer[0] == 0x7F || buffer[0] == 0x08) {
            size_t row, col;
            core_backspace();
            core_get_pos(&row, &col);
            term_clear();
            // Временное решение отрисовки
            for (int i = 0; i < total_lines(); i++) {
                char* line = get_line(i);
                term_draw_line(line, i);
            }
            term_set_pos(col+1, row+1);
            continue;
        }
        // Enter
        if (buffer[0] == 0x0D || buffer[0] == 0x0A) {
            core_insert_newline();
            size_t row, col;
            core_backspace();
            core_get_pos(&row, &col);
            // Временное решение отрисовки
            for (int i = 0; i < total_lines(); i++) {
                char* line = get_line(i);
                term_draw_line(line, i);
            }
            term_set_pos(col+1, row+1);
            continue;
        }

        size_t row, col;
        core_insert_char(buffer[0]);
        core_get_pos(&row, &col);
        //term_clear();
        // Временное решение отрисовки
        for (int i = 0; i < total_lines(); i++) {
            char* line = get_line(i);
            term_draw_line(line, i);
        }
        term_set_pos(col+1, row+1);
    }
}