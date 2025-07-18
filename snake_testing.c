#include "snake.h"

int main(int argc, char **argv)
{
    game_t *game = game_init();
    snake_move(game);
    snake_move(game);
    snake_move(game);
    snake_move(game);
    game_print(game, LOGGING);
    game_free(game);
    return 0;
}