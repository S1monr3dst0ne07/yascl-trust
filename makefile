
CFLAGS := -std=c99 -pedantic-errors -g3

run: build
	./main prg/mandel-color.yap 

build:
	cc $(CFLAGS) src/main.c -o main


