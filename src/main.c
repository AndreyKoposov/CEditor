#include <stdlib.h>
#include <stdio.h>
#include <signal.h>

#include "terminal.h"

// Segmention fault
void sigsegv_handler(int signum) {
    term_quit_raw();
    exit(signum);
}
// Terminate
void sigterm_handler(int signum) {
    term_quit_raw();
    exit(signum);
}
// Abort
void sigabrt_handler(int signum) {
    term_quit_raw();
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
    // Рисуем UI
    term_draw_footer();
    // Главный цикл
    char buffer[3] = {0};
    while (1) {
        // Отрисовка кадра
        term_render();
        // Чтение байтов
        term_read(buffer);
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
                    term_left();
                    break;
                case 'D':
                    term_right();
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