#ifndef CORE_H
#define CORE_H


typedef struct document Document;

int core_load(const char* path);
int core_save();

int core_insert_newline();
int core_insert_char(char c);
int core_backspace();

int core_move_right();
int core_move_left();
int core_move_up();
int core_move_down();

int core_get_pos(size_t* row, size_t* col);

char* get_line(int l);
int total_lines();


#endif