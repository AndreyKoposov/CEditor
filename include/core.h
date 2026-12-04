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

void core_scroll_up();
void core_scroll_down();
void core_scroll_left();
void core_scroll_right();

Coords core_move_right();
Coords core_move_left(size_t screen_width);
Coords core_move_up();
Coords core_move_down();
void core_to_begin();

Coords core_get_pos();
size_t core_scroll_v();
size_t core_scroll_h();

void core_free();
char* core_line(int l);
size_t core_total_lines();
const char* core_filename();


#endif