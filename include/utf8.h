#ifndef UTF8_H
#define UTF8_H

#include <stddef.h>
#include <stdint.h>


size_t utf8_extra_bytes(char byte);
uint32_t utf8_decode(char s1, char s2);
size_t utf8_encode(uint32_t cp, char* buf);


#endif