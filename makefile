
CFLAGS := -std=c99 -pedantic-errors -g3

run: build
	./main src/main.yap anchor.out
	diff yascl/anchor.out yascl/boot/yascl

build:
	cc $(CFLAGS) src/main.c -o main


