#ifndef TERM_H
#define TERM_H


size_t get_width();
size_t get_height();
int term_to_raw();
int term_clear();
char term_next();
int term_read(char* buffer, ssize_t bytes);
int term_write(const char* buffer, ssize_t bytes);
int term_set_pos(size_t col, size_t row);
int term_set_pos_with_offset(size_t col, size_t row);
void term_quit_raw(void);
int term_print_esc(const char* esc) ;

#endif