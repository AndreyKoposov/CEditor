#include <string.h>
#include <ctype.h>

#include "cstructsv2/structs/btree.h"

#include "lexer.h"
#include "cell.h"

// Keywords
static char* _key_words[] = {
    "if", "else", "switch", "case", "default", "for", "while", "do", "break", 
    "continue", "return", "goto", "auto", "register", "static", "extern", "typedef", 
    "const", "volatile", "inline", "restrict", "sizeof", "_Alignas", "_Alignof", 
    "_Generic", "_Static_assert", "struct", "union", "enum", "asm", "_Atomic", 
    "_Noreturn", "_Thread_local"
};

static char* _types[] = {
    "void", "char", "short", "int", "long", 
    "float", "double", "signed", "unsigned", "bool"
};

static char* _puncts[] = {
    "{", "}", "[", "]", "(", ")", ",", ";" 
};

static char* _preproc[] = {
    "#define", "#include", "#ifdef", "#ifndef",
    "#endif", "#region", "#endregion", 
};

static char* _operators[] = {
    "+", "-", "*", "/", "=", "==", "->", ".", "%"
};


typedef enum lexer_state {
    NORMAL, IN_COMMENT
} State;

// static State prev_state = NORMAL;

uint32_t _get_cp(Vector* cells, size_t i) {
    if (i >= vecsize(cells)) return 0;

    Cell cell = *(Cell*)vecat(cells, i);
    return cell.code_point;
}

bool _contains(char* arr[], size_t len, char* str) {
    for (size_t i = 0; i < len; i++) {
        if (strcmp(arr[i], str) == 0)
            return true;
    }
    return false;
}

Vector* lexer_parse_line(Vector* cells) {
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    Token token = {0};
    Vector* string = vector(sizeof(char), NULL, NULL);
    for (size_t i = 0; i < vecsize(cells); i++) {
        veccle(string);
        token.start = 0;
        token.end = 0;

        Cell cell = *(Cell*)vecat(cells, i);
        uint32_t cp = cell.code_point;

        // Конец строки
        if (cp == '\0') {
            break;
        }
        // Пробел
        else if (cp == ' ') {
            token.type = T_WHITESPACE;
            token.start = i;
            token.end = i;
        }
        // Буква
        else if (isalpha(cp) || cp == '_' || cp == '#') {
            token.start = i;
            // Читаем, пока не наткнемся на символ, который не буква и не цифра
            while (isalpha(cp) || isdigit(cp) || cp == '_') {
                vecpush(string, &cp);
                i++;
                if (i >= vecsize(cells)) break;
                cp = _get_cp(cells, i);
            }
            token.end = --i;
            char terminator = '\0';
            vecpush(string, &terminator);
            
            char* str_begin = vecat(string, 0);
            if (_contains(_key_words, 33, str_begin)) token.type = T_KEYWORD;
            else 
            if (_contains(_preproc, 7, str_begin)) token.type = T_PREPROC;
            else 
            if (_contains(_types, 10, str_begin)) token.type = T_TYPE;
            else token.type = T_IDENT;
        }
        // Число
        else if (isdigit(cp)) {
            token.start = i;
            // Читаем, пока не наткнемся на символ, который не цифра
            while (isdigit(cp) || isalpha(cp) || cp == '.') {
                i++;
                if (i >= vecsize(cells)) break;
                cp = _get_cp(cells, i);
            }
            token.end = --i;
            token.type = T_NUMBER;
        }
        // Строка
        else if (cp == '"') {
            token.start = i;
            do {
                i++;
                if (i >= vecsize(cells)) break;
                cp = _get_cp(cells, i);
            } while (cp != '"');
            token.end = i;
            token.type = T_STRING;
        }
        // Символ
        else if (cp == '\'') {
            token.start = i;
            do {
                i++;
                if (i >= vecsize(cells)) break;
                cp = _get_cp(cells, i);
            } while (cp != '"');
            token.end = i;
            token.type = T_CHAR;
        }
        // Комментарии
        else if (cp == '/' && _get_cp(cells, i+1) == '/') {
            token.start = i;
            token.end = vecsize(cells)-2;
            token.type = T_COMMENT_LINE;
            vecpush(tokens, &token);
            break;
        }
        // Прочее
        else {
            char buf[2] = { cp, '\0' };
            // Оператор
            if (_contains(_operators, 9, buf)) {
                token.start = i;
                token.type = T_OPERATOR;
                if (_get_cp(cells, i+1) == '=' ||
                    _get_cp(cells, i+1) == '>') {
                    token.end = i+1;
                    i++;
                }
                else {
                    token.end = i;
                }

            }
            // Пунктуация
            else if (_contains(_puncts, 8, buf)) {
                token.start = i;
                token.end = i;
                token.type = T_PUNCT;
            }
            // Ошибка
            else {
                token.start = i;
                token.end = i;
                token.type = T_ERROR;
            }
        }
        vecpush(tokens, &token);
    }
    vecdes(string);

    return tokens;
}