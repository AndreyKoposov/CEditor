#ifndef TERM_H
#define TERM_H


int term_to_raw();
int term_clear();
int term_read(char* buffer, ssize_t bytes);
int term_write(const char* buffer, ssize_t bytes);
int term_set_pos(size_t row, size_t col);
int term_save();
int term_copy();
void term_quit_raw(void);
int term_draw_line(const char* line, size_t num);

int term_up();
int term_down();
int term_left();
int term_right();

int term_render();

#endif