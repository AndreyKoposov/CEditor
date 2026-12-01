#ifndef CORE_H
#define CORE_H


typedef struct document Document;

int core_load(const char* path);

char* get_line(int l);
int total_lines();

#endif