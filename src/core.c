#include <stdio.h>
#include <stdlib.h>

#include "core.h"
#include "cell.h"
#include "utf8.h"
#include "lexer.h"

#define MAX_FILE_SIZE 1024*1024

typedef enum selection_state {
    S_NONE, S_FIRST, S_SECOND
} SState;

typedef struct document {
    Vector* lines;
    const char* filename;
    int dirty;
    size_t row;
    size_t col;
    size_t scroll_v;
    size_t scroll_h;
} Document; 

Document doc = {NULL, NULL, 0, 0, 0, 0, 0};

static Vector* clipboard = NULL;

Coords sel1 = {0};
Coords sel2 = {0};
SState sel_state = S_NONE;

Vector* _get_current_line() {
    Vector** line_ptr = vecat(doc.lines, doc.row);
    Vector* line = *line_ptr;

    return line;
}

Coords core_get_pos() {
    Coords coords = {doc.col, doc.row};
    return coords;
}

size_t core_scroll_v() {
    return doc.scroll_v;
}

size_t core_scroll_h() {
    return doc.scroll_h;
}

// Navigation
Coords core_move_up() {
    Coords coords = {doc.col, doc.row};

    // Если строка первая, то ничего не делаем
    if (doc.row == 0) 
        return coords;
    
    // Получаем предыдущую строку
    Vector** prev_line = vecat(doc.lines, doc.row-1);

    // Если текущая позиция в строке больше чем длина предыдущей строки, то переходим в конец строки
    if (doc.col > vecsize(*prev_line)-1) {
        doc.col = vecsize(*prev_line)-1;
        
        // Если строка за границей экрана, то скроллим влево
        if (doc.scroll_h > vecsize(*prev_line)-1)
            doc.scroll_h = vecsize(*prev_line)-1;
    }

    // Подинмаемся на строку вверх
    doc.row--;

    coords.col = doc.col;
    coords.row = doc.row;

    return coords;
}

Coords core_move_down() {
    Coords coords = {doc.col, doc.row};

    // Если строка последняя, то ничего не делаем
    if (doc.row == vecsize(doc.lines)-1) 
        return coords;

    // Получаем следующую строку
    Vector** next_line = vecat(doc.lines, doc.row+1);

    // Если текущая позиция дальше размера следующей строки, то переходим в её конец
    if (doc.col > vecsize(*next_line)-1) {
        doc.col = vecsize(*next_line)-1;

        // Если строка за границей экрана, то скроллим влево
        if (doc.scroll_h > vecsize(*next_line)-1)
            doc.scroll_h = vecsize(*next_line)-1;
    }

    // Опускаемся на нижнюю строку
    doc.row++;

    coords.col = doc.col;
    coords.row = doc.row;

    return coords;
}

Coords core_move_right() {
    Coords coords = {doc.col, doc.row};

    // Получаем текущю строку
    Vector* line = _get_current_line();

    // Если мы в конце строки (не считая '\0'), то переходим на новую строку, если она есть, иначе двигаемся вправо
    if (doc.col >= vecsize(line)-1) {
        if (doc.row < vecsize(doc.lines)-1) {
            doc.col = 0;
            doc.row++;
            doc.scroll_h = 0;
        }
    }
    else
        doc.col++;

    coords.col = doc.col;
    coords.row = doc.row;

    return coords;
}

Coords core_move_left(size_t screen_width) {
    Coords coords = {doc.col, doc.row};

    // Если мы в начале строки, то переходим на конец предыдущей строки, если она есть, иначе двигаемся влево
    if (doc.col == 0) {
        if (doc.row > 0) {
            // Получаем предыдущую строку
            Vector** prev_line = vecat(doc.lines, doc.row-1);

            doc.col = vecsize(*prev_line)-1;
            doc.row--;

            // Если строка за границей экрана, то скроллим на разницу между длинами
            if (screen_width < vecsize(*prev_line)-1)
                doc.scroll_h = vecsize(*prev_line) - screen_width;
        }
    }
    else
        doc.col--;

    coords.col = doc.col;
    coords.row = doc.row;

    return coords;
}

void core_to_begin() {
    doc.col = 0;
    doc.row = 0;
}

// Scroll
void core_scroll_up() {
    if (doc.scroll_v > 0) {
        doc.scroll_v--;
    }
}

void core_scroll_down() {
    if (doc.scroll_v < vecsize(doc.lines)-1) {
        doc.scroll_v++;
    }
}

void core_scroll_left() {
    if (doc.scroll_h > 0) {
        doc.scroll_h--;
    }
}

void core_scroll_right() {
    Vector* line = _get_current_line();
    if (doc.scroll_h < vecsize(line) - 1) {
        doc.scroll_h++;
    }
}

// I/O
int core_load(const char* path) {
    // Открываем файл
    FILE *f = fopen(path, "rb");
    if (!f) {
        perror("fopen");
        return -1;
    }
    // Узнаем размера файла и проверяем
    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (fsize > MAX_FILE_SIZE) {
        fclose(f);
        return -1;
    }
    // Создаем список строк
    Vector* lines = vector(sizeof(Vector*), NULL, NULL);
    // Загружаем построчно
    char next = 0;
    Cell terminator = {'\0', C_NONE, C_NONE};
    Vector* buffer = vector(sizeof(Cell), NULL, NULL);
    while (1) {
        next = getc(f);

        if (next == '\n' || next == EOF) {
            // Конец строки
            vecpush(buffer, &terminator);
            // Новая строка
            Vector* new_line = vecclone(buffer);
            vecpush(lines, &new_line);
            // Очистка
            veccle(buffer);
        }
        else {
            Cell cell = {0};
            size_t to_read = utf8_extra_bytes(next);
            // ASCII
            if (to_read == 0) {
                cell.code_point = next;
            }
            // 2 Bytes
            else if (to_read == 1) {
                char second = getc(f);
                cell.code_point = utf8_decode(next, second);
            }
            // >2 Bytes
            else {
                for (size_t i = 0; i < to_read; i++)
                    getc(f);
                cell.code_point = 0xFFFD;
            }
            vecpush(buffer, &cell);
        }
        if (next == EOF)
            break;
    }
    // Закрываем файл
    if (fclose(f) != 0) return -1;
    // Удаляем буфер
    vecdes(buffer);
    // Настраиваем документ
    doc.lines = lines;
    doc.filename = path;
    doc.row = vecsize(doc.lines) - 1;
    doc.col = 0;

    clipboard = vector(sizeof(Cell), NULL, NULL);

    return 0;
}

int core_save() {
    // Если файл не изменен, ничего не делаем
    if (doc.dirty == 0) return 0;
    // Проверяем имя файла
    if (!doc.filename) return -1;
    // Открываем файл
    FILE *f = fopen(doc.filename, "w");
    if (!f) {
        perror("fopen");
        return -1;
    }
    // Сохраняем построчно
    for (size_t i = 0; i < vecsize(doc.lines); i++) {
        Vector** line = vecat(doc.lines, i);
        // Проходим по всем символам не включая '\0'
        for (size_t j = 0; j < vecsize(*line)-1; j++) {
            Cell* next = vecat(*line, j);

            char buffer[2] = {0};
            size_t to_put = utf8_encode((*next).code_point, buffer);
            putc(buffer[0], f);
            if (to_put == 2)
                putc(buffer[1], f);
        }
        if (i < vecsize(doc.lines)-1)
            putc('\n', f);
    }
    // Закрываем файл
    if (fclose(f) != 0) return -1;
    doc.dirty = 0;

    return 0;
}

// Mutations
int core_insert_newline() {
    Vector* line = _get_current_line();
    Vector* newline = vector(sizeof(Cell), NULL, NULL);

    // Переносим символы в новую строку
    for (size_t i = doc.col; i < vecsize(line); i++) {
        Cell* c = vecat(line, i);
        vecpush(newline, c);
    }
    // Удаляем скопированные элементы из текущей строки
    veceraser(line, doc.col, vecsize(line)-1);
    // Добавляем новую строку
    vecinsert(doc.lines, doc.row+1, &newline);
    doc.col = 0;
    doc.row += 1;
    doc.scroll_h = 0;

    doc.dirty = 1;

    return 0;
}

int core_insert_char(uint32_t c) {
    if (c == '\n') 
        core_insert_newline();
    else {
        Vector* line = _get_current_line();
        Cell cell = {c, C_NONE, C_NONE};
        vecinsert(line, doc.col, &cell);
        doc.col++;
    }

    doc.dirty = 1;

    return 0;
}

int core_backspace() {
    Vector* line = _get_current_line();

    if (doc.col == 0 && doc.row > 0) {
        // Получаем предыдущую строку
        Vector* prev_line = *(Vector**)vecat(doc.lines, doc.row-1);
        // Удаляем терминатор
        vecpop(prev_line, NULL);
        // Сохраняем позицию вставки
        size_t pos = vecsize(prev_line);
        // Переносим символы из текущей строки в предыдущую
        for (size_t i = 0; i < vecsize(line); i++) {
            Cell* c = vecat(line, i);
            vecpush(prev_line, c);
        }
        // Удаляем строку из документа
        vecerase(doc.lines, doc.row);
        // Освобождаем память от строки
        vecdes(line);
        // Переходим в позицию склейки строк
        doc.row--;
        doc.col = pos;

        doc.dirty = 1;
    }
    else {
        if (doc.col > 0) {
            vecerase(line, doc.col-1);
            doc.col--;

            doc.dirty = 1;
        }
    }

    return 0;
}

int core_delete() {
    Vector* line = _get_current_line();

    // Если курсор в конце строки, но текущая строка не последняя
    if (doc.col == vecsize(line) - 1 && doc.row < vecsize(doc.lines) - 1) {
        // Получаем следующую строку
        Vector* next_line = *(Vector**)vecat(doc.lines, doc.row+1);
        // Удаляем терминатор
        vecpop(line, NULL);
        // Переносим символы из следующей строки в текущую
        for (size_t i = 0; i < vecsize(next_line); i++) {
            Cell* c = vecat(next_line, i);
            vecpush(line, c);
        }
        // Удаляем строку из документа
        vecerase(doc.lines, doc.row+1);
        // Освобождаем память от строки
        vecdes(next_line);

        doc.dirty = 1;
    }
    else {
        if (doc.col < vecsize(line)-1) {
            vecerase(line, doc.col);

            doc.dirty = 1;
        }
    }

    return 0;
}

int core_swap(int dir) {
    Vector* line = _get_current_line();

    if (dir == 1 && doc.row > 0) {
        Vector** prev_line = vecat(doc.lines, doc.row-1);
        vecswp(line, *prev_line);
        core_move_up();
    }
    if (dir == 0 && doc.row < vecsize(doc.lines)-1) {
        Vector** next_line = vecat(doc.lines, doc.row+1);
        vecswp(line, *next_line);
        core_move_down();
    }

    doc.dirty = 1;

    return 0;
}

int core_paste_text() {
    if (vecsize(clipboard) == 0) return 0;

    Vector* line = _get_current_line();

    // Удаляем '\0'
    vecpop(line, NULL);

    for (size_t i = 0; i < vecsize(clipboard); i++) {
        Cell* cell = vecat(clipboard, i);
        if (i == vecsize(clipboard)-1) {
            vecpush(line, cell);
            doc.scroll_h = 0;
            doc.col = 0;
        }
        else if (cell->code_point == '\0') {
            vecpush(line, cell);
            line = vector(sizeof(Cell), NULL, NULL);
            vecpush(line, cell);
            vecinsert(doc.lines, doc.row+1, &line);
            doc.col = 0;
            doc.scroll_h = 0;
        }
        else {
            vecinsert(line, doc.col++, cell);
        }
    }

    doc.dirty = 1;

    return 0;
}

int core_cut() {
    if (doc.row <= 0) return 0;

    veccpy(clipboard, _get_current_line());
    vecdes(_get_current_line());
    core_move_up();
    vecerase(doc.lines, doc.row+1);

    doc.dirty = 1;

    return 0;
}

// Utils
void core_free() {
    for (size_t i = 0; i < vecsize(doc.lines); i++) {
        Vector** line = vecat(doc.lines, i);
        vecdes(*line);
    }
    vecdes(doc.lines);
    doc.lines = NULL;

    vecdes(clipboard);
    clipboard = NULL;
}

size_t core_total_lines() {
    return vecsize(doc.lines);
}

Vector* core_lexer_line(size_t l) {
    Vector** line = vecat(doc.lines, l);
    if (l >= vecsize(doc.lines)-1) lexer_reset();
    Vector* tokens = lexer_parse_line(*line);

    for (size_t i = 0; i < vecsize(tokens); i++) {
        Token token = *(Token*)vecat(tokens, i);
        Color color = lexer_get_color(token.type);
        for (size_t j = token.start; j <= token.end && j < vecsize(*line); j++) {
            Cell* cell = vecat(*line, j);
            cell->fg = color;
        }
    }
    vecdes(tokens);

    return *line;
}

const char* core_filename() {
    return doc.filename;
}

bool core_is_saved() {
    return doc.dirty == 0;
}

void core_set_pos(size_t row, size_t col) {
    if (row >= vecsize(doc.lines)) return;

    Vector** line = vecat(doc.lines, row);

    doc.row = row;
    if (col >= vecsize(*line)) {
        doc.col = vecsize(*line)-1;

        // Если строка за границей экрана, то скроллим влево
        if (doc.scroll_h > vecsize(*line)-1)
            doc.scroll_h = vecsize(*line)-1;
    }
    else 
        doc.col = col;
}