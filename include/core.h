#ifndef CORE_H
#define CORE_H


typedef struct document Document;

typedef struct coords {
    size_t col;
    size_t row;
} Coords;

int core_load(const char* path);
int core_save();

int core_insert_newline();
int core_insert_char(char c);
int core_backspace();
int core_delete();

Coords core_move_right();
Coords core_move_left();
Coords core_move_up();
Coords core_move_down();

Coords core_get_pos();

void core_free();
char* get_line(int l);
int total_lines();


#endif