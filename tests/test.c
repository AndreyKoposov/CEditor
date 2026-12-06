#include <CUnit/Basic.h>

#include "test_lexer.h"


CU_ErrorCode cleanup() {
    CU_cleanup_registry();
    return CU_get_error();
}

int main() {
    CU_pSuite lexerS = NULL;

    if (CUE_SUCCESS != CU_initialize_registry()) return CU_get_error();

    lexerS = CU_add_suite("Lexer", NULL, NULL);
    if (lexerS == NULL) cleanup();

    if (!CU_add_test(lexerS, "Test 1", test_1)) cleanup();
    if (!CU_add_test(lexerS, "Test 2", test_2)) cleanup();
    if (!CU_add_test(lexerS, "Test 3", test_3)) cleanup();
    if (!CU_add_test(lexerS, "Test 4", test_4)) cleanup();
    if (!CU_add_test(lexerS, "Test 5", test_5)) cleanup();
    if (!CU_add_test(lexerS, "Test 6", test_6)) cleanup();
    if (!CU_add_test(lexerS, "Test 7", test_7)) cleanup();
    if (!CU_add_test(lexerS, "Test 8", test_8)) cleanup();
    if (!CU_add_test(lexerS, "Test 9", test_9)) cleanup();

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    cleanup();
}