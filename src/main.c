#define _XOPEN_SOURCE 700

#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

#include "terminal.h"
#include "core.h"
#include "render.h"
#include "utf8.h"

#define CTRL_Q 0x11
#define CTRL_C 0x03
#define CTRL_S 0x13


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
            Coords coords = {0};
            int code;
            switch (byte = term_read_next())
            {
                // Mouse
                case '<':
                    code = (term_read_next() - '0') * 10 + (term_read_next() - '0');
                    // ПРоматываем до конца esc последовательности
                    while (byte != 'M')
                        byte = term_read_next();
                    // Скролл вверх
                    if (code == 64)
                        coords = core_move_up();
                    // Скролл вниз
                    if (code == 65)
                        coords = core_move_down();
                    // Скролл влево
                    if (code == 66)
                        coords = core_move_left(term_width());
                    // Скролл впрвао
                    if (code == 67)
                        coords = core_move_right();

                    if (coords.row < core_scroll_v())
                        core_scroll_up();
                    if (coords.row  >= term_height() + core_scroll_v())
                        core_scroll_down();
                    
                    if (coords.col < core_scroll_h())
                        core_scroll_left();
                    if (coords.col >= term_width() + core_scroll_h())
                        core_scroll_right();
                    break;
                // Delete
                case '3':
                    byte = term_read_next();
                    if (byte == '~') {
                        core_delete();
                    }
                    break;
                // UP 
                case 'A':
                    coords = core_move_up();
                    if (coords.row <= core_scroll_v())
                        core_scroll_up();
                    break;
                // DOWN 
                case 'B':
                    coords = core_move_down();
                    if (coords.row >= term_height() + core_scroll_v())
                        core_scroll_down();
                    break;
                // RIGHT
                case 'C':
                    coords = core_move_right();
                    if (coords.col >= term_width() + core_scroll_h())
                        core_scroll_right();
                    break;
                // LEFT
                case 'D':
                    coords = core_move_left(term_width());
                    if (coords.col <= core_scroll_h())
                        core_scroll_left();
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
                if (byte == '{') core_insert_char('}');
                if (byte == '[') core_insert_char(']');
                if (byte == '(') core_insert_char(')');
                if (byte == '"') core_insert_char('"');
                if (byte == '\'') core_insert_char('\'');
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