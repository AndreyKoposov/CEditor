#ifndef CELL_H
#define CELL_H

#include <stdint.h>


typedef enum color {
    C_NONE, C_WHITE, C_BLACK
} Color;

typedef struct cell {
    uint32_t code_point;
    Color fg;
    Color bg;
} Cell;


#endif