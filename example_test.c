#include "utf8.h"

// Комментарий
size_t utf8_extra_bytes(char byte) {
    if ((byte & 0x80) == 0)
        return 0;
    else if ((byte & 0xE0) == 0xC0)
        return 1;
    else if ((byte & 0xF0) == 0xE0)
        return 2;
    else if ((byte & 0xF8) == 0xF0)
        return 3;
    else
        return 0;
}

uint32_t utf8_decode(char s1, char s2) {
    return ((s1 & 0x1F) << 6) | (s2 & 0x3F);
}

size_t utf8_encode(uint32_t cp, char* buf) {
    if (cp < 0x80) {
        buf[0] = (char)cp;
        return 1;
    }
    else if (cp <= 0x7FF) {
        buf[0] = 0xC0 | (cp >> 6);
        buf[1] = 0x80 | (cp & 0x3F);
        return 2;
    }
    else {
        buf[0] = 0;
        return 1;
    }
}
