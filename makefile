
CFLAGS := -std=c99 -pedantic-errors -g3

SHELL := /usr/bin/bash

run: build
	time ./main src/main.yap anchor.out
	diff yascl/anchor.out yascl/boot/yascl

build:
	cc $(CFLAGS) src/main.c -o main


