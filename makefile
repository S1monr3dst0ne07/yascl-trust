
CFLAGS := -std=c99 -pedantic-errors -g3

run: build
	#./main prg/mandel-color.yap
	valgrind ./main

debug:
	gcc $(CFLAGS) src/main.c -o main
	gdb ./main

san:
	gcc $(CFLAGS) -fsanitize=address src/main.c -o main
	./main 2> san-log.txt

build:
	cc $(CFLAGS) src/main.c -o main


