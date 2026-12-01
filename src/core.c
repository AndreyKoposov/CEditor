#include <stdio.h>
#include <stdlib.h>

#include "core.h"
#include "cstructsv2/structs/vector.h"

#define MAX_FILE_SIZE 1024*1024


typedef struct document {
    Vector* lines;
    const char* filename;
    int dirty;
    int row;
    int col;
    int total_lines;
} Document; 

Document doc = {NULL, NULL, 0, 0, 0, 0};

int core_load(const char* path) {
    // Открываем файл
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    // Узнаем размера файла и проверяем
    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (fsize > MAX_FILE_SIZE)
        return -1;
    // Создаем документ
    Vector* lines = vector(sizeof(char*), NULL, NULL);
    doc.lines = lines;
    doc.filename = path;
    // Загружаем построчно
    char next = 0;
    char termintaor = '\0';
    int line_counter = 0;
    int char_counter = 0;
    Vector* buffer = vector(sizeof(char), NULL, NULL);
    while ((next = getc(f)) != EOF) {
        if (next == '\n') {
            vecpush(buffer, &termintaor);
            char* new_line = vectoarr(buffer);
            vecpush(lines, &new_line);
            veccle(buffer);
            line_counter++;
        }
        else {
            vecpush(buffer, &next);
            char_counter++;
        }
    }
    fclose(f);
    vecdes(buffer);
    doc.total_lines = line_counter;

    return 0;
}

int total_lines() {
    return doc.total_lines;
}

char* get_line(int l) {
    char** line = vecat(doc.lines, l);
    return *line;
}