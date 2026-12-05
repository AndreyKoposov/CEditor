#include <regex.h>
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

// Sets
static BTree* key_words = NULL;
static BTree* types = NULL;
static BTree* puncts = NULL;
static BTree* preproc = NULL;
static BTree* operators = NULL;

typedef enum lexer_state {
    NORMAL, IN_COMMENT
} State;

static State prev_state = NORMAL;
static BTree* key_words;

Vector* lexer_parse_line(Vector* cells) {
    Vector* tokens = vector(sizeof(Token), NULL, NULL);

    Token token = {0};
    Vector* string = vector(sizeof(char), NULL, NULL);
    for (size_t i = 0; i < vecsize(cells); i++) {
        Cell cell = *(Cell*)vecat(cells, i);
        uint32_t cp = cell.code_point;

        if (cp == ' ') {
            token.type = T_WHITESPACE;
            token.start = i;
            token.end = i;
        }
        else if (isalpha(cp)) {
            int start = i;
            while (isalpha(cp) || isdigit(cp)) {
                vecpush(string, &cp);
                i++;
            }
            int end = i-1;

            
        }

        vecpush(tokens, &token);
    }
    regfree(&re);

    return tokens;
}

void lexer_init() {
    key_words = btreefromarr(_key_words, sizeof(_key_words), 
                             sizeof(char*), comparator_string, NULL);
    types = btreefromarr(_types, sizeof(_types), 
                             sizeof(char*), comparator_string, NULL);
    puncts = btreefromarr(_puncts, sizeof(_puncts), 
                             sizeof(char*), comparator_string, NULL);
    preproc = btreefromarr(_preproc, sizeof(_preproc), 
                             sizeof(char*), comparator_string, NULL);
    operators = btreefromarr(_operators, sizeof(_operators), 
                             sizeof(char*), comparator_string, NULL);
}