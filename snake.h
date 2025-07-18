#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include <string.h>
#include <ctype.h>
#include <termios.h>
#include <unistd.h>
#include <curses.h>
#include <ncurses.h>

// constants defining types of tiles on the board
#define EMPTY      ' '
#define EDGE_ONE   '|'
#define EDGE_TWO   '_'
#define SNAKE      'O'
#define SNAKE_HEAD '+'
#define PELLET     '$'

// board location constants
#define BOARD_LENGTH   50 // length of each side of the board 
#define EDGE_START     0 // index where an edge lies
#define EDGE_END       49 // also index where an edge lies
#define START          1 // where non-edge tiles start
#define END            48 // where non-edge tiles end

// constants for start location of snake
#define ROW_START      END / 2

// direction constants when used as parameters
#define NORTH 0
#define SOUTH 1
#define EAST  2
#define WEST  3

// constants defining game status
#define INIT    0
#define RUNNING 1
#define DONE    2

// levels for logging
#define NO_LOG  0
#define LOGGING 1

// constants for making the program sleep
#define SLEEP_START     3000000  // for starting and restarting
#define SLEEP_MOVE      100000   // every time the snake moves
#define SLEEP_END       10000000 // how long the end screen shows

// node that represents a part of a list; used both for snake and empty_list
typedef struct node
{
    int row, col; // coordinates of this specific node
    struct node *next; // pointer to next node in snake
}
node_t;

// struct of snake which is an implementation of a queue
typedef struct snake
{
    node_t *front, *rear; // pointers to front and back of snake
    int length; // how many nodes are in the snake
    int curr_direction; // the direction the snake is going in (based on constants defined above)
}
snake_t;

typedef struct empty_list
{
    node_t *front; // pointer to front which can be used to traverse the list
    int length; // how many tiles are empty
}
empty_list_t;

typedef struct game
{
    char **board; // 18 x 18 board grid for gameplay, with extra edges on each side which represent the border
    int num_eaten; // amount of pellets the snake has eaten
    int game_status; // status of the game (constants defined above)
    snake_t *snake; // the actual snake struct which traverses the list
    empty_list_t *empty_list; // list of empty tiles to randomly place pellets in
}
game_t;

// FUNCTIONS FOR LIST (not involving game)
empty_list_t *empty_list_init(); // allocates a list to be used in game_t struct
void empty_list_free(empty_list_t *list); // frees list struct after allocation
void empty_list_add(empty_list_t *list, int row, int col); // adds set of row-col coordinates to the list
int empty_list_remove(empty_list_t *list, int row, int col); // removes set of row-col coordinates to the list
int empty_list_contains(empty_list_t *list, int row, int col); // checks if parameter row-col coordinates are in list
int empty_list_get_random(empty_list_t *list, int *rowP, int *colP); // gets random set of coordinates from the list
void empty_list_print(empty_list_t *list); // prints contents of list, for debugging

// FUNCTIONS FOR SNAKE FUNCTIONALITY (not involving game)
snake_t *snake_init(); // allocates a snake to be used in game_t struct
void snake_free(snake_t *snake); // frees snake struct after allocation
void snake_add_front(snake_t *snake, int row, int col); // adds set of row-col coordinates to the front of the snake
void snake_get_front(snake_t *snake, int *rowP, int *colP); // gets the front row-col coordinates of the snake
void snake_remove_rear(snake_t *snake); // removes the set of row-col coordinates located at the rear of the snake
void snake_get_rear(snake_t *snake, int *rowP, int *colP); // gets the rear row-col coordinates of the snake
int snake_contains(snake_t *snake, int row, int col); // check if a set of row-col coordinates is covered by the snake
void snake_print(snake_t *snake); // print row-col elements in snake for debugging

// FUNCTIONS FOR GAME UTILS
game_t *game_init(); // initializes game struct and fields, initializes snake and empty list
char **board_init(); // initializes a board with either EMPTY or EDGE tiles
int is_edge(int row, int col); // checks if a location on the board is supposed to be an edge
void empty_list_add_all(game_t *game); // adds all spaces in the game to the game struct's empty list
void game_free(game_t *game); // frees game struct and all fields + frees list
void board_free(game_t *game); // frees board associated with game
void game_print(game_t *game, int logging); // prints contents of game in its current state

// FUNCTIONS FOR GAME FUNCTIONALITY
void place_random_pellet(game_t *game); // places a pellet at a random empty location on the board
int snake_move(game_t *game); // moves snake in the direction specified by snake struct
int snake_eat_pellet(game_t *game); // eats a pellet if the snake is about to approach one, increase length of snake

// FUNCTIONS FOR SETTING TERMINAL
void set_terminal(struct termios old, struct termios new);



