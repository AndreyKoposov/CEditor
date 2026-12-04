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


int term_draw_line(const char* line, size_t num, size_t y) {
    char buffer[5];
    int total = snprintf(buffer, 5, "%*zu", 3, num+1);
    term_set_pos(0, y);

    // Включаем серый цвет шрифта
    term_print_esc("\x1b[90;40m");
    term_write(buffer, total);
    term_write(" ", 1);
    // Сбрасываем цвет
    term_print_esc("\x1b[0m");

    term_set_pos_with_offset(0, y);

    size_t line_len = strlen(line);
    if (get_scroll_h() >= line_len) {
        term_print_esc("\x1b[K");
        return 0;
    }
    size_t line_width = line_len - get_scroll_h();
    if (line_width > get_width())
        line_width = get_width();
    term_write(line + get_scroll_h(), line_width);

    term_print_esc("\x1b[K");

    return 0;
}

int render() {
    //term_clear();
    Coords coords = core_get_pos();
    size_t screen_row = coords.row - get_scroll_v();
    size_t screen_col = coords.col - get_scroll_h();
    if (screen_col > get_width() - 1)
        screen_col = get_width() - 1;
    // Прячем курсор
    term_print_esc("\x1b[?25l");
    term_print_esc("\x1b[H");  
    // Временное решение отрисовки
    size_t counter = 0;
    for (size_t i = get_scroll_v(); i < get_scroll_v() + get_height(); i++) {
        if (i >= total_lines()) break;
        char* line = get_line(i);
        term_draw_line(line, i, counter);
        counter++;
    }
    // Coords
    term_print_esc("\x1b[90;40m");
    term_set_pos(0, get_height());
    term_print_esc("\x1b[2K");   
    char buffer[32];
    int total = snprintf(buffer, 32, "Ln %zu, Col %zu", core_get_pos().row+1, core_get_pos().col+1);
    term_write(buffer, total);
    term_print_esc("\x1b[0m");
    // Cursor
    term_set_pos_with_offset(screen_col, screen_row);
    // Показываем курсор
    term_print_esc("\x1b[?25h");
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

    core_to_begin();
    render();

    // Главный цикл
    char byte;
    while (1) {
        // Чтение первого байта
        byte = term_next();
        // Escape
        if (byte == '\x1b') {
            // Чтение следующего байта
            byte = term_next();
            // Проверяем, является ли это esc последовательностью
            if (byte != '[')
                continue;
            // Обработка esc последовательности
            Coords coords = {0};
            int code;
            switch (byte = term_next())
            {
                // Mouse
                case '<':
                    code = (term_next() - '0') * 10 + (term_next() - '0');
                    // ПРоматываем до конца esc последовательности
                    while (byte != 'M')
                        byte = term_next();
                    // Скролл вверх
                    if (code == 64)
                        coords = core_move_up();
                    // Скролл вниз
                    if (code == 65)
                        coords = core_move_down();
                    // Скролл влево
                    if (code == 66)
                        coords = core_move_left(get_width());
                    // Скролл впрвао
                    if (code == 67)
                        coords = core_move_right();

                    if (coords.row < get_scroll_v())
                        core_scroll_up();
                    if (coords.row  >= get_height() + get_scroll_v())
                        core_scroll_down();
                    
                    if (coords.col < get_scroll_h())
                        core_scroll_left();
                    if (coords.col >= get_width() + get_scroll_h())
                        core_scroll_right();

                    render();
                    break;
                // Delete
                case '3':
                    byte = term_next();
                    if (byte == '~') {
                        core_delete();
                        render();
                    }
                    break;
                // UP 
                case 'A':
                    coords = core_move_up();
                    if (coords.row <= get_scroll_v())
                        core_scroll_up();
                    render();
                    break;
                // DOWN 
                case 'B':
                    coords = core_move_down();
                    if (coords.row >= get_height() + get_scroll_v())
                        core_scroll_down();
                    render();
                    break;
                // RIGHT
                case 'C':
                    coords = core_move_right();
                    if (coords.col >= get_width() + get_scroll_h())
                        core_scroll_right();
                    render();
                    break;
                // LEFT
                case 'D':
                    coords = core_move_left(get_width());
                    if (coords.col <= get_scroll_h())
                        core_scroll_left();
                    render();
                    break;
                
                default:
                    break;
            }
        }
        // Quit
        else if (byte == CTRL_Q) {
            term_quit_raw();
            return 0;
        }
        // Copy
        else if (byte == CTRL_C) {
            // TODO
        }
        // Save
        else if (byte == CTRL_S) {
            if (core_save() != 0) return -1;
        }
        // Backspace
        else if (byte == 0x7F || byte == 0x08) {
            core_backspace();
            render();
        }
        // Enter
        else if (byte == 0x0D || byte == 0x0A) {
            core_insert_newline();
            Coords coords = core_get_pos();
            if (coords.row >= get_height() + get_scroll_v())
                core_scroll_down();
            render();
        }
        // TAB
        else if (byte == 0x09) {
            // Needs refactor
            core_insert_char('\t');
            render();
        }
        // Default character
        else {
            core_insert_char(byte);
            Coords coords = core_get_pos();
            if (coords.col >= get_width() + get_scroll_h())
                core_scroll_right();
            render();
        }
    }
}