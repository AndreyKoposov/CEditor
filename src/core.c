#include <stdio.h>
#include <stdlib.h>

#include "core.h"
#include "cstructsv2/structs/vector.h"

#define MAX_FILE_SIZE 1024*1024

#define FOOTER_HEIGHT 1
#define SIDEBAR_WIDTH 4


typedef struct document {
    Vector* lines;
    const char* filename;
    int dirty;
    size_t row;
    size_t col;
} Document; 

Document doc = {NULL, NULL, 0, 0, 0};

Vector* _get_current_line() {
    Vector** line_ptr = vecat(doc.lines, doc.row);
    Vector* line = *line_ptr;

    return line;
}

int core_get_pos(size_t* row, size_t* col) {
    *row = doc.row;
    *col = doc.col;
    
    return 0;
}

// Navigation
int core_move_up() {
    if (doc.row == 0) 
        return 0;
    
    Vector** prev_line = vecat(doc.lines, doc.row-1);
    if (doc.col-SIDEBAR_WIDTH > vecsize(*prev_line)) {
        doc.col = vecsize(*prev_line)-1+SIDEBAR_WIDTH;
    }

    doc.row--;

    return 0;
}

int core_move_down() {
    if (doc.row == vecsize(doc.lines)-1) 
        return 0;

    Vector** next_line = vecat(doc.lines, doc.row+1);
    if (doc.col-SIDEBAR_WIDTH > vecsize(*next_line)) {
        doc.col = vecsize(*next_line)-1+SIDEBAR_WIDTH;
    }

    doc.row++;

    return 0;
}

int core_move_right() {
    Vector* line = _get_current_line();
    if (doc.row < vecsize(doc.lines)-1 && doc.col >= vecsize(line)-1+SIDEBAR_WIDTH) {
        doc.col = SIDEBAR_WIDTH;
        doc.row++;
    }
    else if (doc.col < vecsize(line)-1+SIDEBAR_WIDTH) {
        doc.col++;
    }

    return 0;
}

int core_move_left() {
    Vector** prev_line = vecat(doc.lines, doc.row-1);

    if (doc.col <= SIDEBAR_WIDTH) {
        if (doc.row == 0) 
            return 0;
        doc.col = vecsize(*prev_line)-1+SIDEBAR_WIDTH;
        doc.row--;
    }
    else {
        doc.col--;
    }

    return 0;
}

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
    if (fsize > MAX_FILE_SIZE)
        return -1;
    // Создаем список строк
    Vector* lines = vector(sizeof(Vector*), NULL, NULL);
    // Загружаем построчно
    char next = 0;
    char termintaor = '\0';
    Vector* buffer = vector(sizeof(char), NULL, NULL);
    while (1) {
        next = getc(f);
        if (next == '\n' || next == EOF) {
            // Конец строки
            vecpush(buffer, &termintaor);
            // Новая строка
            Vector* new_line = vecclone(buffer);
            vecpush(lines, &new_line);
            // Очистка
            veccle(buffer);
        }
        else
            vecpush(buffer, &next);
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
    doc.col = SIDEBAR_WIDTH;

    return 0;
}

int core_save() {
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
            char* next = vecat(*line, j);
            putc(*next, f);
        }
        if (i < vecsize(doc.lines)-1)
            putc('\n', f);
    }
    // Закрываем файл
    if (fclose(f) != 0) return -1;
    doc.dirty = 0;

    return 0;
}

int core_insert_newline() {
    Vector* line = _get_current_line();
    Vector* newline = vector(sizeof(char), NULL, NULL);

    // Переносим символы в новую строку
    for (size_t i = doc.col; i < vecsize(line); i++) {
        char* c = vecat(line, i);
        vecpush(newline, c);
    }
    // Удаляем скопированные элемнта из текущей строки
    veceraser(line, doc.col, vecsize(line)-1);
    // Добавляем новую строку
    vecinsert(doc.lines, doc.row+1, &newline);
    core_move_down();

    return 0;
}

int core_insert_char(char c) {
    if (c == '\n') 
        core_insert_newline();
    else {
        Vector* line = _get_current_line();
        vecinsert(line, doc.col-SIDEBAR_WIDTH, &c);
        core_move_right();
    }

    return 0;
}

int core_backspace() {
    Vector* line = _get_current_line();
    Vector* prev_line = *(Vector**)vecat(doc.lines, doc.row-1);

    if (doc.col-SIDEBAR_WIDTH == 0 && doc.row > 0) {
        // Удаляем терминатор
        vecpop(prev_line, NULL);
        // Переносим символы из текущей строки в предыдущую
        for (size_t i = 0; i < vecsize(line); i++) {
            char* c = vecat(line, i);
            vecpush(prev_line, c);
        }
        // Освобождаем память от строки
        vecdes(line);
        // Удаляем строку из документа
        vecerase(doc.lines, doc.row);
    }
    else
        vecerase(line, doc.col-1-SIDEBAR_WIDTH);

    core_move_left();

    return 0;
}


int total_lines() {
    return vecsize(doc.lines);
}

char* get_line(int l) {
    Vector** line = vecat(doc.lines, l);
    return vectoarr(*line);
}