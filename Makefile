all : program testing # builds all programs

program : snake_main.o snake_funcs.o # builds just the main program
	gcc -o program snake_main.o snake_funcs.o -g -lncurses

snake_main.o : snake_main.c snake.h # builds binary file for main 
	gcc -c snake_main.c

snake_funcs.o : snake_funcs.c snake.h # builds binary file for functions
	gcc -c snake_funcs.c

testing : snake_testing.o snake_funcs.o # builds just the testing program
	gcc -o testing snake_testing.o snake_funcs.o -g -lncurses