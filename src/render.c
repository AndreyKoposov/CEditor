#include <stddef.h>
#include <string.h>
#include <stdio.h>

#include "cstructsv2/structs/vector.h"

#include "render.h"
#include "core.h"
#include "terminal.h"
#include "cell.h"
#include "utf8.h"


void _draw_color(Color color) {
    switch (color)
    {
    case C_BLUE:
        term_print_esc("\x1b[94;40m");
        break;
    case C_MAGENTA:
        term_print_esc("\x1b[35;40m");
        break;
    case C_CYAN:
        term_print_esc("\x1b[36;40m");
        break;
    case C_RED:
        term_print_esc("\x1b[31;40m");
        break;
    case C_GREEN:
        term_print_esc("\x1b[32;40m");
        break;
    case C_YELLOW:
        term_print_esc("\x1b[33;40m");
        break;
    case C_BYELLOW:
        term_print_esc("\x1b[93;40m");
        break;
    
    default:
        term_print_esc("\x1b[0m");
        break;
    }
}

void _draw_cell(Cell cell) {
    char buffer[2] = {0};
    size_t to_put = utf8_encode(cell.code_point, buffer);

    _draw_color(cell.fg);

    term_write(buffer, 1);
    if (to_put == 2)
        term_write(buffer+1, 1);

    term_print_esc("\x1b[0m");
}

void _draw_line(Vector* line, size_t line_num, size_t line_pos_y) {
    // Печатаем номер строки
    char buffer[32];
    int total = snprintf(buffer, sizeof(buffer), "%*zu", (int)term_sidebar_width()-1, line_num+1);
    term_set_pos(0, line_pos_y);
    // Включаем серый цвет шрифта
    term_print_esc("\x1b[90;40m");
    term_write(buffer, total);
    term_write(" ", 1);
    // Сбрасываем цвет
    term_print_esc("\x1b[0m");
    // Позиция печати строки
    term_set_pos_with_offset(0, line_pos_y);
    // Если строка за пределами терминала - ничего не печатаем
    size_t line_len = vecsize(line)-1;
    if (core_scroll_h() >= line_len) {
        // Очищаем хвост строки
        term_print_esc("\x1b[K");
        return;
    }
    // Обрезаем строку по шириине терминала
    size_t line_width = line_len - core_scroll_h();
    if (line_width > term_width())
        line_width = term_width();
    // Печатаем строку посимвольно
    for (size_t i = 0; i < line_width; i++) {
        Cell* cell = vecat(line, i + core_scroll_h());
        if (cell->code_point == '\0')
            break;
        else
            _draw_cell(*cell);
    }
    // Очищаем хвост строки
    term_print_esc("\x1b[K");

    return;
}

void render() {
    // Вычисляем и сохраняем позицию на терминале
    Coords coords = core_get_pos();
    size_t screen_row = coords.row - core_scroll_v();
    size_t screen_col = coords.col - core_scroll_h();
    // Проверяем на переполнение
    if (screen_row > term_height() - 1)
        screen_row = term_height() - 1;
    if (screen_col > term_width() - 1)
        screen_col = term_width() - 1;
    // Прячем курсор
    term_print_esc("\x1b[?25l");
    // Ставим курсор терминала в начало
    term_print_esc("\x1b[H");  
    // Рисуем строки
    size_t line_pos = 0;
    for (size_t i = core_scroll_v(); i < core_scroll_v() + term_height(); i++) {
        if (i >= core_total_lines()) break;
        Vector* line = core_lexer_line(i);
        _draw_line(line, i, line_pos);
        line_pos++;
    }
    // Очищаем нижнюю часть терминала
    for (size_t i = core_total_lines() - core_scroll_v(); i < term_height(); i++) {
        term_set_pos(0, i);
        term_print_esc("\x1b[2K");
    }
    // Цвет шрифта - серый
    term_print_esc("\x1b[90;40m");
    term_set_pos(0, term_height());
    // Очищаем строку
    term_print_esc("\x1b[2K");   
    char buffer[64];
    // Метка о измененном файле
    char star = core_is_saved() ? ' ' : '*';
    int total = snprintf(buffer, sizeof(buffer), 
                        "Ln %zu, Col %zu  Spaces: 4  UTF-8  %s%c", core_get_pos().row+1, 
                        core_get_pos().col+1, core_filename(), star);
    term_write(buffer, total);
    // Сбрасываем цвет
    term_print_esc("\x1b[0m");
    // Восстанавливаем курсор
    term_set_pos_with_offset(screen_col, screen_row);
    // Показываем курсор
    term_print_esc("\x1b[?25h");
}