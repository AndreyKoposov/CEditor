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
    term_set_pos(0, num);

    term_print_esc("\x1b[90;40m");
    term_write(buffer, total);
    term_print_esc("\x1b[0m");

    term_set_pos_with_offset(0, num);
    term_write(line, strlen(line));

    term_print_esc("\x1b[K");

    return 0;
}

int render() {
    Coords coords = core_get_pos();
    // Временное решение отрисовки
    for (int i = 0; i < total_lines(); i++) {
        char* line = get_line(i);
        term_draw_line(line, i);
    }
    term_set_pos_with_offset(coords.col, coords.row);
    return 0;
}

void sig_handler(int signum) {
    term_quit_raw();
    _exit(128 + signum);
}

void atexit_handler() {
    term_quit_raw();
    core_free();
}

int main(int argc, char* argv[]) {
    // Проверка аргументов
    if (argc != 2) {
        printf("Usage: ceditor <filename>");
        return -1;
    }
    // Регистрируем atexit
    if (atexit(atexit_handler) != 0) 
        return -1;
    // Загружаем файл
    if (core_load(argv[1]) != 0) return -1;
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

    render();

    // Главный цикл
    char buffer[4] = {0};
    while (1) {
        // Чтение первого байта
        if (term_read(buffer, 1) != 0) break;
        // Отрисовка кадра
        // TODO
        // Escape
        if (buffer[0] == '\x1b') {
            // Читаем следующие 2 байта
            if (term_read(buffer+1, 2) != 0) continue;
            // Проверяем, является ли это esc последовательностью
            if (buffer[1] != '[')
                continue;
            // Обработка esc последовательности
            Coords coords = {0};
            switch (buffer[2])
            {
                case '3':
                    // Читаем 4-ый байт
                    if (term_read(buffer+3, 1) != 0) break;
                    // Delete
                    if (buffer[3] == '~') {
                        core_delete();
                        term_clear();
                        render();
                    }
                    break;
                case 'A':
                    coords = core_move_up();
                    term_set_pos_with_offset(coords.col, coords.row);
                    break;
                case 'B':
                    coords = core_move_down();
                    term_set_pos_with_offset(coords.col, coords.row);
                    break;
                case 'C':
                    coords = core_move_right();
                    term_set_pos_with_offset(coords.col, coords.row);
                    break;
                case 'D':
                    coords = core_move_left();
                    term_set_pos_with_offset(coords.col, coords.row);
                    break;
                
                default:
                    break;
            }
        }
        // Quit
        else if (buffer[0] == CTRL_Q) {
            term_quit_raw();
            term_clear();
            return 0;
        }
        // Copy
        else if (buffer[0] == CTRL_C) {
            // TODO
        }
        // Save
        else if (buffer[0] == CTRL_S) {
            if (core_save() != 0) return -1;
        }
        // Backspace
        else if (buffer[0] == 0x7F || buffer[0] == 0x08) {
            core_backspace();
            term_clear();
            render();
        }
        // Enter
        else if (buffer[0] == 0x0D || buffer[0] == 0x0A) {
            core_insert_newline();
            term_clear();
            render();
        }
        // TAB
        else if (buffer[0] == 0x09) {
            core_insert_char(' ');
            core_insert_char(' ');
            core_insert_char(' ');
            core_insert_char(' ');
            render();
        }
        // Default character
        else {
            core_insert_char(buffer[0]);
            render();
        }
    }
}