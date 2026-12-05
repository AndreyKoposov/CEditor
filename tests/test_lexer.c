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