#ifndef TERM_H
#define TERM_H


size_t term_sidebar_width();
size_t term_width();
size_t term_height();

char term_read_next();
int term_write(const char* buffer, ssize_t bytes);

int term_update_bounds();
int term_set_pos(size_t col, size_t row);
int term_set_pos_with_offset(size_t col, size_t row);
int term_print_esc(const char* esc) ;

int term_to_raw();
void term_quit_raw(void);

#endif