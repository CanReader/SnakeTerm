#ifndef _runtime_config_h
#define _runtime_config_h

#include <cstdbool>

struct GameSettings {
    // pause in microseconds between frames
    unsigned int pause_us = 200000; // default 200ms
    // display characters (defaults taken from macros.h)
    char body_char = '@';
    char head_west = '<';
    char head_north = '^';
    char head_east = '>';
    char head_south = 'v';
    char food_char = '*';
    // random seed (0 = use time)
    unsigned int seed = 0;
    // hide score
    bool hide_score = false;
    // auto restart on game over
    bool auto_restart = false;
    // invert controls
    bool invert_controls = false;
    // if true the snake wraps around the map edges (disable borders)
    bool wrap_borders = false;
};

extern GameSettings settings;

#endif
