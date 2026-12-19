CFLAGS = -Wall -Wextra -g -fsanitize=address,undefined
LDFLAGS = -fsanitize=address,undefined

VPATH = src

all: main

main: main.o -lcjson readers.o # main depends on: main.o, linking cJSON, readers.o

run: main
	@./main

watch:
	@find src -type f | entr -c make run

clean:
	@$(RM) main *.o

.PHONY: all run clean watch
