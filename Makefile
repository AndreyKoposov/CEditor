CC 		?= gcc
CFLAGS  ?= -Wall -Wextra -O2 -Wpedantic -Iinclude
TFLAGS  := -Wall -Wextra -O0 -Wpedantic -Iinclude -Itests -g
AR 		:= ar
ARFLAGS := rcs
VFLAGS 	:= valgrind --leak-check=full --track-origins=yes

SRC 	:= src
TESTS   := tests
BUILD   := build
EXAMPLE := examples
APP  	:= ceditor

APP_MAIN   := $(SRC)/main.c
COMMON_SRC := $(filter-out $(APP_MAIN), $(wildcard $(SRC)/*.c))


.PHONY: app test clean

app: ${COMMON_SRC} ${APP_MAIN}
	${CC} ${CFLAGS} $^ -o ${BUILD}/${APP}

test: ${COMMON_SRC} ${TESTS}/*.c 
	${CC} ${TFLAGS} $^ -o ${BUILD}/test

clean:
	rm -r $(BUILD) ; mkdir -p build