#ifndef _macros_h
#define _macros_h

#define MAP_WIDTH 20
#define MAP_HEIGHT 20
#define MAP_CHAR '.'
#define MAP_END 30
#define SNAKE_CHAR '@' /* body */
// Choose distinct head glyphs that point in the travel direction
#define SNAKE_HEAD_WEST '<'
#define SNAKE_HEAD_NORTH '^'
#define SNAKE_HEAD_EAST '>'
#define SNAKE_HEAD_SOUTH 'v'
#define SNAKE_FOOD_CHAR '*'

#define INITIAL_SNAKE_LENGTH 3

#define PAUSE_LENGTH 1000 * 200 // 200 milliseconds

#endif
