CC 		?= gcc
CFLAGS  ?= -Wall -Wextra -O0 -Wpedantic -Iinclude -g
TFLAGS  := -Wall -Wextra -O0 -Wpedantic -Iinclude -Itests -g
AR 		:= ar
ARFLAGS := rcs
VFLAGS 	:= valgrind --leak-check=full --track-origins=yes -s --show-leak-kinds=all
STRUCTS := -I$$HOME/.local/include -I$$HOME/.local/include/cstructsv2 -L$$HOME/.local/lib/cstructsv2 -lcstructs

SRC 	:= src
TESTS   := tests
BUILD   := build
EXAMPLE := examples
APP  	:= ceditor

APP_MAIN   := $(SRC)/main.c
COMMON_SRC := $(filter-out $(APP_MAIN), $(wildcard $(SRC)/*.c))


.PHONY: app test clean run run_tests

app: ${COMMON_SRC} ${APP_MAIN}
	${CC} ${CFLAGS} $^ ${STRUCTS} -o ${BUILD}/${APP}

test: ${COMMON_SRC} ${TESTS}/*.c 
	${CC} ${TFLAGS} $^ ${STRUCTS} -lcunit -o ${BUILD}/test

run: app
	${VFLAGS} ${BUILD}/ceditor $(file)

run_tests: test
	${VFLAGS} ${BUILD}/test

clean:
	rm -r $(BUILD) ; mkdir -p build