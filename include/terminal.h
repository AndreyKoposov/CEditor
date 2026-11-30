#ifndef TERM_H
#define TERM_H


int term_create();
int term_clear();
int term_read(char* buffer);
int term_write(char* buffer, size_t bytes);
int term_set_pos(size_t row, size_t col);
int term_save();
int term_copy();
int term_quit();


#endif