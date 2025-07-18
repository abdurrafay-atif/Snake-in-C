#include "snake.h"

/*
    This main method provides the game 
    loop in order to play a 
    terminal-based implementation of snake game.

    The game is implemented in methods written
    in the "snake_funcs.c" file, with the header
    file being located in "snake.h"
*/
int main(int argc, char **argv)
{
    // set terminal
    struct termios old, new;
    set_terminal(old, new);

    // set rand generator
    srand(time(NULL));

    // set ncurses for live gameplay
    initscr();
    cbreak(); // disable line buffering
    noecho(); // don't show input on screen (so WASD don't get printed)
    nodelay(stdscr, TRUE); // program doesn't wait for user to give input
    curs_set(0);

GAME_INIT: 
    // how-to-play
    printw("\nW --> Move Up\n");
    printw("A --> Move Left\n");
    printw("S --> Move Down\n");
    printw("D --> Move Right\n");
    printw("Q --> Quit\n");
    printw("R --> Restart\n");

    // set up game and start screen
    game_t *game = game_init();
    printw("Starting in 3 seconds...\n");
    refresh();
    usleep(SLEEP_START);

    // loop until user loses
    while(snake_move(game))
    {
        // get user input, make it uppercase
        char input = getch(); 
        input = (input == ERR) ? 0 : toupper(input); 
        // chain of if-else to determine what to do upon obtaining input
        // note that a move cannot be done that is the opposite of the current move
        if(input == 'W' && game->snake->curr_direction != SOUTH)
        {
            game->snake->curr_direction = NORTH;
        }
        else if(toupper(input) == 'A' && game->snake->curr_direction != EAST)
        {
            game->snake->curr_direction = WEST;
        }
        else if(toupper(input) == 'S' && game->snake->curr_direction != NORTH)
        {
            game->snake->curr_direction = SOUTH;
        }
        else if(toupper(input) == 'D' && game->snake->curr_direction != WEST)
        {
            game->snake->curr_direction = EAST;
        }
        else if(toupper(input) == 'Q')
        {
            break;
        }
        else if(toupper(input) == 'R')
        {
            clear();
            game_free(game);
            printw("Restarting...");
            usleep(SLEEP_START);
            goto GAME_INIT;
        }
        clear();
        game_print(game, NO_LOG);
        refresh();
        usleep(SLEEP_MOVE);
    }
    clear();
    // end screen
    printw("You lose!\n");
    printw("You were able to gather up %d pellets!\n", game->num_eaten);
    game_print(game, NO_LOG);
    refresh();
    usleep(SLEEP_END);
    clear();
    endwin();
    game_free(game);
    return 0;
}