CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=c11 -Iinclude

all: libbase128.a base128_cli

base128.o: src/base128.c include/base128.h
	$(CC) $(CFLAGS) -c src/base128.c -o base128.o

libbase128.a: base128.o
	ar rcs libbase128.a base128.o

base128_cli: src/main.c libbase128.a
	$(CC) $(CFLAGS) src/main.c libbase128.a -o base128_cli

clean:
	rm -f *.o *.a base128_cli base128_cli.exe

.PHONY: all clean
