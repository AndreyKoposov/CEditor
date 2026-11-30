#ifndef TERM_H
#define TERM_H


int term_to_raw();
int term_clear();
int term_read(char* buffer);
int term_write(char* buffer, size_t bytes);
int term_set_pos(size_t row, size_t col);
int term_save();
int term_copy();
int term_quit_raw();

int term_up();
int term_down();
int term_left();
int term_right();

int term_render();
int term_draw_footer();

#endif