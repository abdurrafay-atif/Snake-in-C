#include "snake.h"

// array of states that can be obtained when printing game
char *status_arr[3] = {"INIT", "RUNNING", "DONE"};

// arrays that determine direction to move tile (NORTH, SOUTH, EAST, WEST)
int dir_x[4] = {0, 0, 1, -1};
int dir_y[4] = {-1, 1, 0, 0};

////////////////////////
// FUNCTIONS FOR LIST // 
////////////////////////

// allocates space for an empty_list with 0 nodes
empty_list_t *empty_list_init()
{
    empty_list_t *empty_list = malloc(sizeof(empty_list_t));
    empty_list->front = NULL;
    empty_list->length = 0;
    return empty_list;
}

// frees space allocated by empty_list and all nodes in it
void empty_list_free(empty_list_t *list)
{
    node_t *curr = list->front;
    while(curr != NULL)
    {
        node_t *deallocate = curr;
        curr = curr->next;
        free(deallocate);
    }
    free(list);
}

/*
    Adds given row-col elements on board to the empty_list
    Indicates that this spot has no tiles
    List add is done at the front
*/
void empty_list_add(empty_list_t *list, int row, int col)
{
    node_t *new_node = malloc(sizeof(node_t));
    new_node->row = row;
    new_node->col = col;
    if(list->length == 0) // special case, no elements in list
    {
        new_node->next = NULL;
    }
    else
    {
        new_node->next = list->front;
    }
    list->front = new_node;
    list->length++;
}

/*
    Removes element with given row-col elements from the empty list
    uses a list traversal in order to find the element

    If the row-col elements are found return 1. if not found return 0
*/
int empty_list_remove(empty_list_t *list, int row, int col)
{
    node_t *curr = list->front;
    node_t *prev = NULL;
    // loop until element with row-col coordinates is found or list traversal is complete
    while(curr != NULL)
    {
        if(curr->row == row && curr->col == col) // removal now occurs
        {
            node_t *deallocate = curr;
            if(curr == list->front) // special case, move front
            {
                list->front = list->front->next;
            }
            else
            {
                prev->next = curr->next;
            }
            free(deallocate);
            list->length--;
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0; // row-col elements were not found
}

/*
    Checks if a given row-col coordinates are in the empty_list

    Returns 1 if in the list, if not found returns 0
*/
int empty_list_contains(empty_list_t *list, int row, int col)
{
    node_t *curr = list->front;
    while(curr != NULL)
    {
        if(curr->row == row && curr->col == col)
        {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

/*
    Gets a random set of row-col coordinates from empty_list and assigns them to parameter row/col 
    If list is empty this method cannot work and returns 0 for failure, otherwise return 1 for success
*/
int empty_list_get_random(empty_list_t *list, int *rowP, int *colP)
{
    if(list->length == 0) // cannot get random coordinates
    {
        return 0;
    }
    int rand_index = rand() % list->length; // generate random index
    // loop until element at index is found
    node_t *curr = list->front;
    int index = 0;
    while(index != rand_index)
    {
        curr = curr->next;
        index++;
    }
    *rowP = curr->row;
    *colP = curr->col;
    return 1; // random coordinates successfully found
}

// prints all contents of the empty_list for debugging
void empty_list_print(empty_list_t *list)
{
    printf("List Length: %d\n", list->length);
    printf("INDEX ROW COL\n");
    node_t *curr = list->front;
    int index = 0;
    while(curr != NULL)
    {
        printf("%3d    %d   %d\n", index, curr->row, curr->col);
        curr = curr->next;
        index++;
    }
}

//////////////////////////
// FUNCTIONS FOR SNAKE // 
////////////////////////

// initializes the snake and its start location on the board
snake_t *snake_init()
{
    snake_t *snake = malloc(sizeof(snake_t));
    snake->length = 0; // starting length
    snake->curr_direction = EAST; // starting direction
    snake->front = NULL;
    snake->rear = NULL;
    return snake;
}

// free all nodes and snake struct
void snake_free(snake_t *snake)
{
    node_t *curr = snake->rear;
    while(curr != NULL)
    {
        node_t *deallocate = curr;
        curr = curr->next;
        free(deallocate);
    }
    free(snake);
}

// adds node to the head of the snake, occurs when snake moves and when snake eats a pellet
// note: despite being the front, it actually exists on the back for O(1) operations
void snake_add_front(snake_t *snake, int row, int col)
{
    node_t *new_node = malloc(sizeof(node_t));
    new_node->row = row;
    new_node->col = col;
    new_node->next = NULL;
    if(snake->front == NULL) // special case, first addition of snake
    {
        snake->front = new_node;
        snake->rear = new_node;
    }
    else
    {
        snake->front->next = new_node;
        snake->front = new_node;
    }
    snake->length++;      
}

// obtain row-col elements of snake's front
void snake_get_front(snake_t *snake, int *rowP, int *colP)
{
    *rowP = snake->front->row;
    *colP = snake->front->col;
}

// removes the rear node of the snake
// note: despite being the rear, in actually exists at the front for O(1) operations
void snake_remove_rear(snake_t *snake)
{
    node_t *deallocate = snake->rear;
    snake->rear = deallocate->next;
    free(deallocate);
    snake->length--;
}

// obtain row-col elements of snake's rear node
void snake_get_rear(snake_t *snake, int *rowP, int *colP)
{
    *rowP = snake->rear->row;
    *colP = snake->rear->col;
}

// checks if the snake exists on a row-col pair to check if the snake is hitting itself
int snake_contains(snake_t *snake, int row, int col)
{
    node_t *curr = snake->rear;
    while(curr != NULL)
    {
        if(curr->row == row && curr->col == col)
        {
            return 1; // exists in the snake
        }
        curr = curr->next;
    }
    return 0; // does not exist in the snake
}

// prints all row-col elements of board contained by snake for debugging purposes
void snake_print(snake_t *snake)
{   
    printf("Snake Length: %d\n", snake->length);
    printf("INDEX ROW COL\n");
    node_t *curr = snake->rear;
    int index = 0;
    while(curr != NULL)
    {
        printf("%3d    %d   %d\n", index, curr->row, curr->col);
        curr = curr->next;
        index++;
    }
}

////////////////////////////////////
// FUNCTIONS FOR GAME INIT + FREE //
////////////////////////////////////

// allocates space for game struct, allocates space for board, snake struct & empty_list 
game_t *game_init()
{
    // initialize fields
    game_t *game = malloc(sizeof(game_t));
    game->num_eaten = 0;
    game->game_status = INIT;
    game->board = board_init(game);
    game->snake = snake_init();
    game->empty_list = empty_list_init();
    empty_list_add_all(game);
    // add initial components
    game->board[ROW_START][2] = SNAKE;
    game->board[ROW_START][3] = SNAKE;
    game->board[ROW_START][4] = SNAKE_HEAD;
    empty_list_remove(game->empty_list, ROW_START, 2);
    empty_list_remove(game->empty_list, ROW_START, 3);
    empty_list_remove(game->empty_list, ROW_START, 4);
    snake_add_front(game->snake, ROW_START, 2);
    snake_add_front(game->snake, ROW_START, 3);
    snake_add_front(game->snake, ROW_START, 4);
    place_random_pellet(game);
    return game;
}

// initializes the board associated with the game struct with EDGE & EMPTY spaces, returns the board at the end
char **board_init()
{
    char **board = malloc(sizeof(char) * BOARD_LENGTH * BOARD_LENGTH); // allocate space for rows
    for(int row = 0; row < BOARD_LENGTH; row++)
    {
        // allocate space for each set of columns
        board[row] = malloc(sizeof(char) * BOARD_LENGTH);
        for(int col = 0; col < BOARD_LENGTH; col++)
        {
            if(is_edge(row, col) && (col == EDGE_START || col == EDGE_END))
            {
                board[row][col] = EDGE_ONE;
            }
            else if(is_edge(row, col) && (row == EDGE_START || row == EDGE_END))
            {
                board[row][col] = EDGE_TWO;
            }
            else
            {
                board[row][col] = EMPTY;
            }
        }
    }
    return board;
}

// adds all empty coordinates in the game struct to the game struct's list (upon initialization)
void empty_list_add_all(game_t *game)
{
    for(int row = START; row <= END; row++)
    {
        for(int col = START; col <= END; col++)
        {
            empty_list_add(game->empty_list, row, col);
        }
    }
}

/*
    An edge is any location on the board
    that is on the sides of the 2D array board

    Returns 1 if row-col is edge, otherwise returns 0
*/
int is_edge(int row, int col)
{
    if(row == EDGE_START || col == EDGE_START || row == EDGE_END || col == EDGE_END)
    {
        return 1;
    }
    return 0;
}

// frees game struct and all associated fields
void game_free(game_t *game)
{
    board_free(game);
    snake_free(game->snake);
    empty_list_free(game->empty_list);
    free(game);
}

// frees all content of the board associated with the games; first all column sets and then the rows
void board_free(game_t *game)
{
    for(int row = 0; row < BOARD_LENGTH; row++)
    {
        free(game->board[row]);
    }
    free(game->board);
}

// print the contents of the game, certain contents only printed when debugging
void game_print(game_t *game, int logging)
{
    if(logging) printf("\n");
    else        printw("\n");
    // print game board
    for(int row = EDGE_START; row <= EDGE_END; row++)
    {
        for(int col = EDGE_START; col <= EDGE_END; col++)
        {
            if(logging) printf("%c", game->board[row][col]);
            else        printw("%c", game->board[row][col]);
        }
        if(logging) printf("\n");
        else        printw("\n");
    }
    if(logging) printf("\n");
    else        printw("\n");
    // print pellets eaten
    if(logging) printf("# of Pellets Eaten: %d\n", game->num_eaten);
    else        printw("# of Pellets Eaten: %d\n", game->num_eaten);
    // print miscellaneous components (only when logging)
    if(logging)
    {
        printf("game status: %s\n", status_arr[game->game_status]);
        snake_print(game->snake);
    }
}

///////////////////////////////////////
// FUNCTIONS FOR GAME FUNCTIONALITY //
/////////////////////////////////////

// places a pellet at a random location on the board that is empty
void place_random_pellet(game_t *game)
{
    // get random row-col elements from empty_list
    int row, col;
    empty_list_get_random(game->empty_list, &row, &col);
    // update board and remove from empty list
    game->board[row][col] = PELLET;
    empty_list_remove(game->empty_list, row, col);
}

/*
    Moves the snake in the direction the snake is currently in
    
    First removes the rear element of snake, and updates the board so
    the location on the board is no longer occupied by the "snake"

    Then updates front so it is no longer the head (meaning its location is now a part of the body).
    The next row-col element is added to the front and its location is updated to be part of the snake.

    Also tries to eat a pellet if it exists 
*/
int snake_move(game_t *game)
{
    // if eating pellet ignore rest of this method
    if(snake_eat_pellet(game))
    {
        return 2; // eating pellet
    }
    // update previous rear's location and then remove it
    int row, col; 
    snake_get_rear(game->snake, &row, &col);
    game->board[row][col] = EMPTY;
    snake_remove_rear(game->snake);
    empty_list_add(game->empty_list, row, col);
    // update current front to no longer be the head
    snake_get_front(game->snake, &row, &col);
    game->board[row][col] = SNAKE;
    // update row-col coordinates
    row += dir_y[game->snake->curr_direction];
    col += dir_x[game->snake->curr_direction];
    // check if move is illegal (ends game if it is)
    if(is_edge(row, col) || snake_contains(game->snake, row, col)) 
    {
        game->game_status = DONE;
        return 0; // fail
    }
    // update board and snake struct with new row-col coordinates
    snake_add_front(game->snake, row, col);
    game->board[row][col] = SNAKE_HEAD;
    empty_list_remove(game->empty_list, row, col);
    return 1; // success
}

// eat a pellet if it is being approached exit code 1 if pellet was eaten, exit code 0 if no pellet at front
int snake_eat_pellet(game_t *game)
{
    // get front and direction of snake
    node_t *front = game->snake->front;
    int curr_direction = game->snake->curr_direction;
    // check if front is actually a pellet
    if(game->board[front->row + dir_y[curr_direction]][front->col + dir_x[curr_direction]] != PELLET)
    {
        return 0; // not a pellet
    }
    // update current front to no longer be the head
    int row, col;
    snake_get_front(game->snake, &row, &col);
    game->board[row][col] = SNAKE;
    // update row-col to be at the pellet and set it to be the snake head
    row += dir_y[curr_direction];
    col += dir_x[curr_direction];
    snake_add_front(game->snake, row, col);
    game->board[row][col] = SNAKE_HEAD;
    // add to the pellet counter and add a new random pellet to the board
    game->num_eaten++;
    place_random_pellet(game);
    return 1; // successful eaten pellet
}

/////////////////////////////////////
// FUNCTIONS FOR SETTING TERMINAL //
///////////////////////////////////

// sets the terminal so user can sent input without needing to press "enter"
void set_terminal(struct termios old, struct termios new)
{
    tcgetattr(STDIN_FILENO, &old);
    new = old;
    new.c_lflag &= (~ICANON & ~ECHO);
    new.c_cc[VMIN] = 1; // one character allowed per loop
    new.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new);
}