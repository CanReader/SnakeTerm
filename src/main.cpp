#include <stdio.h>
#include <string>
#include <iostream>
#include <cstdio>
#include <algorithm>
#include <unistd.h>
#include <bits/stdc++.h>
#include "input.h"
#include "snake.h"
#include "snake_map.h"
#include <utility>
#include "macros.h"
#include "runtime_config.h"

using namespace std;

Snake snake;
SnakeMap snake_map(&snake);

void initialize()
{
    input_init();
    input_enter_off();
}

bool is_game_end()
{
    bool result = false;
    pair<int, int> snake_head = snake.snake_head;
    if (snake_head.first < 0 || snake_head.first >= MAP_HEIGHT || snake_head.second < 0 || snake_head.second >= MAP_WIDTH)
    {
        result = true;
    }
    if (snake.is_dead)
    {
        result = true;
    }
    return result;
}

void game_over()
{
    cout << "GAME IS OVER" << endl;
}

void start_game()
{
    for (;;)
    {
        /* main play loop */
        while (!is_game_end())
        {
            snake.update_movement();
            snake_map.redraw();
            usleep(settings.pause_us);
            snake.validate_direction();
        }

        /* reached game over */
        game_over();

        /* stop the input thread so it doesn't keep blocking on getchar */
        snake.stop_input_thread();

        if (settings.auto_restart)
        {
            /* automatically restart without prompting */
            snake.reset();
            snake_map.update_snake_food(true);
            snake.start_input_thread();
            continue;
        }

        /* restore canonical input so we can read a normal line */
        input_enter_on();

        cout << "Press 'r' to restart or 'q' to quit: " << flush;
        int c = 0;
        do
        {
            c = getchar();
        } while (c != 'r' && c != 'R' && c != 'q' && c != 'Q');

        if (c == 'r' || c == 'R')
        {
            /* prepare for restart */
            input_enter_off();
            snake.reset();
            snake_map.update_snake_food(true);
            continue;
        }
        else
        {
            /* quit */
            input_enter_on();
            break;
        }
    }
}

int main(int argc, char **argv)
{
    // parse simple command-line arguments into settings
    for (int i = 1; i < argc; ++i)
    {
        string arg = string(argv[i]);
        if (arg == "--help" || arg == "-h")
        {
            cout << "Usage: snake [options]\n"
                 << "  --speed <ms>           set frame delay in milliseconds (default 200)\n"
                 << "  --body <char>          set snake body character\n"
                 << "  --head-w <char>        set head char when moving west\n"
                 << "  --head-n <char>        set head char when moving north\n"
                 << "  --head-e <char>        set head char when moving east\n"
                 << "  --head-s <char>        set head char when moving south\n"
                 << "  --head <4chars>        set head chars as WN E S sequence (e.g. '<^>v')\n"
                 << "  --food <char>          set food character\n"
                 << "  --seed <num>           set RNG seed (0 = time)\n"
                 << "  --hide-score           hide the score display\n"
                 << "  --auto-restart         automatically restart on game over\n"
                 << "  --invert-controls      invert movement controls\n"
                 << "  --disable-borders      enable wrap-around (pass from edge to opposite)\n"
                 << "  -h, --help             show this help\n";
            return 0;
        }
        else if (arg == "--speed" && i + 1 < argc)
        {
            settings.pause_us = (unsigned int)(stoul(string(argv[++i])) * 1000u);
        }
        else if (arg == "--body" && i + 1 < argc)
        {
            settings.body_char = string(argv[++i])[0];
        }
        else if (arg == "--head-w" && i + 1 < argc)
        {
            settings.head_west = string(argv[++i])[0];
        }
        else if (arg == "--head-n" && i + 1 < argc)
        {
            settings.head_north = string(argv[++i])[0];
        }
        else if (arg == "--head-e" && i + 1 < argc)
        {
            settings.head_east = string(argv[++i])[0];
        }
        else if (arg == "--head-s" && i + 1 < argc)
        {
            settings.head_south = string(argv[++i])[0];
        }
        else if (arg == "--head" && i + 1 < argc)
        {
            string v = string(argv[++i]);
            if (v.size() >= 4)
            {
                settings.head_west = v[0];
                settings.head_north = v[1];
                settings.head_east = v[2];
                settings.head_south = v[3];
            }
        }
        else if (arg == "--food" && i + 1 < argc)
        {
            settings.food_char = string(argv[++i])[0];
        }
        else if (arg == "--seed" && i + 1 < argc)
        {
            settings.seed = (unsigned int)stoul(string(argv[++i]));
        }
        else if (arg == "--hide-score")
        {
            settings.hide_score = true;
        }
        else if (arg == "--auto-restart")
        {
            settings.auto_restart = true;
        }
        else if (arg == "--disable-borders")
        {
            settings.wrap_borders = true;
        }
        else if (arg == "--invert-controls")
        {
            settings.invert_controls = true;
        }
        else
        {
            cerr << "Unknown argument: " << arg << " (use --help)\n";
        }
    }

    initialize();
    start_game();
    return 0;
}
