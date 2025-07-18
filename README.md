A basic snake game built in C through the terminal.

Downloading: 
1. Download this repository into your computer.
2. Navigate to the associated folder.
3. Type "make all" in terminal to compile all files.
4. Type "./program" to run the game.

Playing: 
* Compatible with WASD.
* I used ncurses library in order to be able to refresh the screen and accept user input without 
line buffering or the program waiting for the user input.
* User's score of # of pellets eaten is printed below the board
* User can press Q to quit the game and R to restart the game

Configuration: 
* This game can be configured by modifying some of the constant values in the "snake.h" file
* The size of the board should be a square. This can be maintained by having BOARD_LENGTH be 1 value higher than
EDGE_END, and EDGE_END being 1 value higher than END
* You can configure how fast or slow the snake can be by changing the value OF SLEEP_MOVE

Implementation
* Similar to the 2048 project I did, this project relies on an "empty list" that keeps track of empty tiles, 
which is primarily done in order to randomly place pellets when they get eaten
* The "snake" struct has its own set of methods and is implemented in a Deque fashion, in order to be able
to both remove from the end of the snake and add to the front of the snake. Getter methods are also implemented so that the board can be updated. A contains method is used to check if the snake is hitting itself. 
* One note about the snake struct is that despite their names, the "front" of the snake is actually at the end of the Deque, and the "rear" is at the front of the Deque. This was done so the operations at these ends are efficient and so I don't need to use a Doubly Linked List implementation
* The implementation of the game_t struct is fairly similar to how I implemented the game_t struct for the 2048 game, except that the game_t struct is also initialized to have the snake and the random pellet already added into the board.
* The methods to update the board based on the snake's movement rely on methods relating to the empty_list and the snake_t structs