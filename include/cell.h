#ifndef CELL_H
#define CELL_H

#include <stdint.h>


typedef enum color {
    C_NONE, C_BLUE, C_MAGENTA, C_RED,
    C_GREEN, C_CYAN, C_YELLOW, C_BYELLOW
} Color;

typedef struct cell {
    uint32_t code_point;
    Color fg;
    Color bg;
} Cell;


#endif