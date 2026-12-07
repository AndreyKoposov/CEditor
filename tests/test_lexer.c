#include <CUnit/Basic.h>

#include "lexer.h"
#include "cell.h"


void test_1(void) {
    // Arrange
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    Cell cell_1 = {'v', C_NONE, C_NONE};
    Cell cell_2 = {'o', C_NONE, C_NONE};
    Cell cell_3 = {'i', C_NONE, C_NONE};
    Cell cell_4 = {'d', C_NONE, C_NONE};
    Cell cell_5 = {'\0', C_NONE, C_NONE};

    vecpush(cells, &cell_1);
    vecpush(cells, &cell_2);
    vecpush(cells, &cell_3);
    vecpush(cells, &cell_4);
    vecpush(cells, &cell_5);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 1);

    Token token = *(Token*)vecat(tokens, 0);
    CU_ASSERT_EQUAL(token.start, 0);
    CU_ASSERT_EQUAL(token.end, 3);
    CU_ASSERT_EQUAL(token.type, T_TYPE);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_2(void) {
    // Arrange
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    Cell cell_1 = {'v', C_NONE, C_NONE};
    Cell cell_2 = {'a', C_NONE, C_NONE};
    Cell cell_3 = {'r', C_NONE, C_NONE};
    Cell cell_4 = {' ', C_NONE, C_NONE};
    Cell cell_5 = {'\0', C_NONE, C_NONE};

    vecpush(cells, &cell_1);
    vecpush(cells, &cell_2);
    vecpush(cells, &cell_3);
    vecpush(cells, &cell_4);
    vecpush(cells, &cell_5);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 2);

    Token token1 = *(Token*)vecat(tokens, 0);
    Token token2 = *(Token*)vecat(tokens, 1);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 2);
    CU_ASSERT_EQUAL(token1.type, T_IDENT);

    CU_ASSERT_EQUAL(token2.start, 3);
    CU_ASSERT_EQUAL(token2.end, 3);
    CU_ASSERT_EQUAL(token2.type, T_WHITESPACE);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_3(void) {
    // Arrange
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    Cell cell_1 = {'v', C_NONE, C_NONE};
    Cell cell_2 = {' ', C_NONE, C_NONE};
    Cell cell_3 = {'+', C_NONE, C_NONE};
    Cell cell_4 = {'c', C_NONE, C_NONE};
    Cell cell_5 = {'\0', C_NONE, C_NONE};

    vecpush(cells, &cell_1);
    vecpush(cells, &cell_2);
    vecpush(cells, &cell_3);
    vecpush(cells, &cell_4);
    vecpush(cells, &cell_5);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 4);

    Token token1 = *(Token*)vecat(tokens, 0);
    Token token2 = *(Token*)vecat(tokens, 1);
    Token token3 = *(Token*)vecat(tokens, 2);
    Token token4 = *(Token*)vecat(tokens, 3);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 0);
    CU_ASSERT_EQUAL(token1.type, T_IDENT);

    CU_ASSERT_EQUAL(token2.start, 1);
    CU_ASSERT_EQUAL(token2.end, 1);
    CU_ASSERT_EQUAL(token2.type, T_WHITESPACE);

    CU_ASSERT_EQUAL(token3.start, 2);
    CU_ASSERT_EQUAL(token3.end, 2);
    CU_ASSERT_EQUAL(token3.type, T_OPERATOR);

    CU_ASSERT_EQUAL(token4.start, 3);
    CU_ASSERT_EQUAL(token4.end, 3);
    CU_ASSERT_EQUAL(token4.type, T_IDENT);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_4(void) {
    // Arrange
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    Cell cell_1 = {'v', C_NONE, C_NONE};
    Cell cell_2 = {'+', C_NONE, C_NONE};
    Cell cell_3 = {'3', C_NONE, C_NONE};
    Cell cell_4 = {'7', C_NONE, C_NONE};
    Cell cell_5 = {'\0', C_NONE, C_NONE};

    vecpush(cells, &cell_1);
    vecpush(cells, &cell_2);
    vecpush(cells, &cell_3);
    vecpush(cells, &cell_4);
    vecpush(cells, &cell_5);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 3);

    Token token1 = *(Token*)vecat(tokens, 0);
    Token token2 = *(Token*)vecat(tokens, 1);
    Token token3 = *(Token*)vecat(tokens, 2);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 0);
    CU_ASSERT_EQUAL(token1.type, T_IDENT);

    CU_ASSERT_EQUAL(token2.start, 1);
    CU_ASSERT_EQUAL(token2.end, 1);
    CU_ASSERT_EQUAL(token2.type, T_OPERATOR);

    CU_ASSERT_EQUAL(token3.start, 2);
    CU_ASSERT_EQUAL(token3.end, 3);
    CU_ASSERT_EQUAL(token3.type, T_NUMBER);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_5(void) {
    // Arrange
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    Cell cell_1 = {'/', C_NONE, C_NONE};
    Cell cell_2 = {'/', C_NONE, C_NONE};
    Cell cell_3 = {' ', C_NONE, C_NONE};
    Cell cell_4 = {'7', C_NONE, C_NONE};
    Cell cell_5 = {'\0', C_NONE, C_NONE};

    vecpush(cells, &cell_1);
    vecpush(cells, &cell_2);
    vecpush(cells, &cell_3);
    vecpush(cells, &cell_4);
    vecpush(cells, &cell_5);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 1);

    Token token1 = *(Token*)vecat(tokens, 0);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 3);
    CU_ASSERT_EQUAL(token1.type, T_COMMENT_LINE);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_6(void) {
    // Arrange
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    Cell cell_1 = {'v', C_NONE, C_NONE};
    Cell cell_2 = {'-', C_NONE, C_NONE};
    Cell cell_3 = {'>', C_NONE, C_NONE};
    Cell cell_4 = {'c', C_NONE, C_NONE};
    Cell cell_5 = {'\0', C_NONE, C_NONE};

    vecpush(cells, &cell_1);
    vecpush(cells, &cell_2);
    vecpush(cells, &cell_3);
    vecpush(cells, &cell_4);
    vecpush(cells, &cell_5);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 3);

    Token token1 = *(Token*)vecat(tokens, 0);
    Token token2 = *(Token*)vecat(tokens, 1);
    Token token3 = *(Token*)vecat(tokens, 2);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 0);
    CU_ASSERT_EQUAL(token1.type, T_IDENT);

    CU_ASSERT_EQUAL(token2.start, 1);
    CU_ASSERT_EQUAL(token2.end, 2);
    CU_ASSERT_EQUAL(token2.type, T_OPERATOR);

    CU_ASSERT_EQUAL(token3.start, 3);
    CU_ASSERT_EQUAL(token3.end, 3);
    CU_ASSERT_EQUAL(token3.type, T_IDENT);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_7(void) {
    // Arrange
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    Cell cell_1 = {'(', C_NONE, C_NONE};
    Cell cell_2 = {'4', C_NONE, C_NONE};
    Cell cell_3 = {'u', C_NONE, C_NONE};
    Cell cell_4 = {')', C_NONE, C_NONE};
    Cell cell_5 = {'\0', C_NONE, C_NONE};

    vecpush(cells, &cell_1);
    vecpush(cells, &cell_2);
    vecpush(cells, &cell_3);
    vecpush(cells, &cell_4);
    vecpush(cells, &cell_5);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 3);

    Token token1 = *(Token*)vecat(tokens, 0);
    Token token2 = *(Token*)vecat(tokens, 1);
    Token token3 = *(Token*)vecat(tokens, 2);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 0);
    CU_ASSERT_EQUAL(token1.type, T_PUNCT);

    CU_ASSERT_EQUAL(token2.start, 1);
    CU_ASSERT_EQUAL(token2.end, 2);
    CU_ASSERT_EQUAL(token2.type, T_NUMBER);

    CU_ASSERT_EQUAL(token3.start, 3);
    CU_ASSERT_EQUAL(token3.end, 3);
    CU_ASSERT_EQUAL(token3.type, T_PUNCT);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_8(void) {
    // Arrange
    //#include <stdio.h>
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    char* str = "#include <stdio.h>";
    for (size_t i = 0; i < strlen(str); i++) {
        Cell cell = {str[i], C_NONE, C_NONE};
        vecpush(cells, &cell);
    }
    Cell cell = {'\0', C_NONE, C_NONE};
    vecpush(cells, &cell);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 7);

    Token token1 = *(Token*)vecat(tokens, 0);
    Token token2 = *(Token*)vecat(tokens, 1);
    Token token3 = *(Token*)vecat(tokens, 2);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 7);
    CU_ASSERT_EQUAL(token1.type, T_PREPROC);

    CU_ASSERT_EQUAL(token2.start, 8);
    CU_ASSERT_EQUAL(token2.end, 8);
    CU_ASSERT_EQUAL(token2.type, T_WHITESPACE);

    CU_ASSERT_EQUAL(token3.start, 9);
    CU_ASSERT_EQUAL(token3.end, 9);
    CU_ASSERT_EQUAL(token3.type, T_OPERATOR);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}

void test_9(void) {
    // Arrange
    //#include <stdio.h>
    Vector* cells = vector(sizeof(Cell), NULL, NULL);
    char* str = "    printf(\"Hello, world!\");";
    for (size_t i = 0; i < strlen(str); i++) {
        Cell cell = {str[i], C_NONE, C_NONE};
        vecpush(cells, &cell);
    }
    Cell cell = {'\0', C_NONE, C_NONE};
    vecpush(cells, &cell);

    // Act
    Vector* tokens = lexer_parse_line(cells);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(tokens);
    CU_ASSERT_EQUAL(vecsize(tokens), 9);

    Token token1 = *(Token*)vecat(tokens, 0);
    Token token2 = *(Token*)vecat(tokens, 4);
    Token token3 = *(Token*)vecat(tokens, 5);
    Token token4 = *(Token*)vecat(tokens, 6);
    Token token5 = *(Token*)vecat(tokens, 7);
    Token token6 = *(Token*)vecat(tokens, 8);

    CU_ASSERT_EQUAL(token1.start, 0);
    CU_ASSERT_EQUAL(token1.end, 0);
    CU_ASSERT_EQUAL(token1.type, T_WHITESPACE);

    CU_ASSERT_EQUAL(token2.start, 4);
    CU_ASSERT_EQUAL(token2.end, 9);
    CU_ASSERT_EQUAL(token2.type, T_IDENT);

    CU_ASSERT_EQUAL(token3.start, 10);
    CU_ASSERT_EQUAL(token3.end, 10);
    CU_ASSERT_EQUAL(token3.type, T_PUNCT);

    CU_ASSERT_EQUAL(token4.start, 11);
    CU_ASSERT_EQUAL(token4.end, 25);
    CU_ASSERT_EQUAL(token4.type, T_STRING);

    CU_ASSERT_EQUAL(token5.start, 26);
    CU_ASSERT_EQUAL(token5.end, 26);
    CU_ASSERT_EQUAL(token5.type, T_PUNCT);

    CU_ASSERT_EQUAL(token6.start, 27);
    CU_ASSERT_EQUAL(token6.end, 27);
    CU_ASSERT_EQUAL(token6.type, T_PUNCT);

    // Clean
    vecdes(cells);
    vecdes(tokens);
}