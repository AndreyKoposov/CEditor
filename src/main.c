#define _XOPEN_SOURCE 700

#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#include "terminal.h"
#include "core.h"
#include "render.h"
#include "utf8.h"

#define CTRL_Q 0x11
#define CTRL_C 0x03
#define CTRL_S 0x13


int _ctoi(char c) {
    return c - '0';
}

int _parse_mouse(int*b, int* x, int* y) {
    // ESC [ < b ; x ; y M
    // Число b
    char b1 = term_read_next();
    char byte = term_read_next();
    if (isdigit(byte)) {
        *b = _ctoi(b1)*10 + _ctoi(byte);
        // Пропускаем ;
        term_read_next();
    }
    else {
        *b = _ctoi(b1);
    }
    Vector* stack = vector(sizeof(char), NULL, NULL);
    // Число X
    *x = 0;
    char _x;
    while (isdigit(_x = term_read_next())) {
        vecpush(stack, &_x);
    }
    size_t c = 1;
    while (vecsize(stack) > 0) {
        char s;
        vecpop(stack, &s);
        *x += _ctoi(s) * c;
        c *= 10;
    }
    // Число Y
    *y = 0;
    char _y;
    while (isdigit(_y = term_read_next())) {
        vecpush(stack, &_y);
    }
    c = 1;
    while (vecsize(stack) > 0) {
        char s;
        vecpop(stack, &s);
        *y += _ctoi(s) * c;
        c *= 10;
    }
    vecdes(stack);

    return 0;
}

void _modifiers() {
    // Пропускаем ;
    term_read_next();
    char byte = term_read_next();
    switch (byte)
    {
    // ALT
    case '3':
        byte = term_read_next();
        // UP
        if (byte == 'A')
            core_swap(1);
        // DOWN
        if (byte == 'B')
            core_swap(0);
        break;
    
    default:
        term_read_next();
        break;
    }
}

void sig_handler(int signum) {
    term_quit_raw();
    _exit(128 + signum);
}

void atexit_handler() {
    term_quit_raw();
    core_free();
}

void _move_right() {
    Coords coords = core_move_right();
    if (coords.col >= term_width() + core_scroll_h())
        core_scroll_right();
}

void _move_left() {
    Coords coords = core_move_left(term_width());
    if (coords.col <= core_scroll_h())
        core_scroll_left();
}

void _move_up() {
    Coords coords = core_move_up();
    if (coords.row < core_scroll_v())
        core_scroll_up();
}

void _move_down() {
    Coords coords = core_move_down();
    if (coords.row >= term_height() + core_scroll_v())
        core_scroll_down();
}

int main(int argc, char* argv[]) {
    // Проверка аргументов
    if (argc != 2) {
        printf("Usage: ceditor <filename>\n");
        return -1;
    }
    // Загружаем файл
    if (core_load(argv[1]) != 0) return -1;
    // Регистрируем atexit
    if (atexit(atexit_handler) != 0) 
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
    // Устанавливаем курсор документа в начало
    core_to_begin();
    // Главный цикл
    char byte;
    while (1) {
        // Отрисовываем кадр
        render();
        // Чтение первого байта
        byte = term_read_next();
        // Escape
        if (byte == '\x1b') {
            // Чтение следующего байта
            byte = term_read_next();
            // Проверяем, является ли это esc последовательностью
            if (byte != '[')
                continue;
            // Обработка esc последовательности
            int code, x, y;
            size_t X = 0, Y = 0;
            switch (byte = term_read_next())
            {
                // Mouse
                case '<':
                    // Получаем координаты нажатой клетки
                    _parse_mouse(&code, &x, &y);
                    // Переводим координаты терминала в координаты документа
                    X = (size_t)x-1-term_sidebar_width() + core_scroll_h();
                    Y = (size_t)y-1 + core_scroll_v();
                    // Скролл вверх
                    if (code == 64) {
                        _move_up();
                    }
                    // Скролл вниз
                    if (code == 65) {
                        _move_down();
                    }
                    // Скролл влево
                    if (code == 66) {
                        _move_left();
                    }
                    // Скролл впрвао
                    if (code == 67) {
                        _move_right();
                    }
                    // Нажатие левой кнопки
                    if (code == 0) {
                        core_set_pos(Y, X);
                    }
                    
                    break;
                // Delete
                case '3':
                    byte = term_read_next();
                    if (byte == '~') {
                        core_delete();
                    }
                    break;
                // Modifiers
                case '1':
                    _modifiers();
                    break;
                // UP 
                case 'A':
                    _move_up();
                    break;
                // DOWN 
                case 'B':
                    _move_down();
                    break;
                // RIGHT
                case 'C':
                    _move_right();
                    break;
                // LEFT
                case 'D':
                    _move_left();
                    break;
                
                default:
                    break;
            }
        }
        // Quit
        else if (byte == CTRL_Q) {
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
        // CTRL + X
        else if (byte == 0x18) {
            core_cut();
        }
        // CTRL + P
        else if (byte == 0x10) {
            core_paste_text();
        }
        // Backspace
        else if (byte == 0x7F || byte == 0x08) {
            core_backspace();
        }
        // Enter
        else if (byte == 0x0D || byte == 0x0A) {
            core_insert_newline();
            Coords coords = core_get_pos();
            if (coords.row >= term_height() + core_scroll_v())
                core_scroll_down();
        }
        // TAB
        else if (byte == 0x09) {
            for (int i = 0; i < 4; i++)
                core_insert_char(' ');
        }
        // Default character
        else {
            size_t to_read = utf8_extra_bytes(byte);

            // ASCII
            if (to_read == 0) {
                core_insert_char(byte);

                // Автодополнение
                if (byte == '{') { core_insert_char('}'); core_move_left(term_width()); }
                if (byte == '[') { core_insert_char(']'); core_move_left(term_width()); }
                if (byte == '(') { core_insert_char(')'); core_move_left(term_width()); }
                if (byte == '"') { core_insert_char('"'); core_move_left(term_width()); }
                if (byte == '\'') { core_insert_char('\''); core_move_left(term_width()); }
            }
            // 2 Bytes
            else if (to_read == 1) {
                char second = term_read_next();
                uint32_t cp = utf8_decode(byte, second);
                core_insert_char(cp);
            }
            // >2 Bytes
            else {
                for (size_t i = 0; i < to_read; i++)
                    term_read_next();
                core_insert_char(0xFFFD);
            }

            Coords coords = core_get_pos();
            // Если печатаем за границу терминала - скроллим вправо
            if (coords.col >= term_width() + core_scroll_h())
                core_scroll_right();
        }
    }
}