#include "snake_map.h"
#include <pthread.h>
#include <iostream>
#include <vector>
#include <utility>
#include <stdlib.h>
#include <time.h>
#include "macros.h"
#include "runtime_config.h"

using namespace std;

SnakeMap::SnakeMap(Snake *snake)
{
    this->snake = snake;
    clear_map(this->map_array);
    if (settings.seed != 0)
    {
        srand(settings.seed);
    }
    else
    {
        srand(time(NULL));
    }
    update_snake_food(true);
}

void SnakeMap::redraw(void)
{
    clear_map(this->map_array);
    for (int i = 0; i < MAP_END; i++)
    {
        cout << endl;
    }
    update_score();
    vector<pair<int, int>> snake_parts = snake->snake_parts;
    for (int i = 0; i < snake_parts.size(); i++)
    {
        pair<int, int> tmp = snake_parts[i];
        map_array[tmp.first][tmp.second] = settings.body_char;
    }
    update_snake_head(map_array, snake);
    update_snake_food(false);
    map_array[snake_food.first][snake_food.second] = settings.food_char;
    for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            cout << map_array[i][j] << " ";
        }
        cout << endl;
    }
}

void SnakeMap::update_snake_food(bool force_update)
{
    if (snake->food_eaten || force_update)
    {
        while (true)
        {
            int random_i = rand() % MAP_WIDTH;
            int random_j = rand() % MAP_HEIGHT;
            if (map_array[random_i][random_j] == MAP_CHAR)
            {
                snake_food = make_pair(random_i, random_j);
                snake->set_snake_food(snake_food);
                snake->food_eaten = false;
                break;
            }
        }
    }
}

void clear_map(char map_array[MAP_HEIGHT][MAP_WIDTH])
{
    for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            map_array[i][j] = MAP_CHAR;
        }
    }
}

void update_snake_head(char map_array[MAP_HEIGHT][MAP_WIDTH], Snake *snake)
{
    char snake_head_char = settings.body_char;
    enum Direction direction = snake->get_direction();
    switch (direction)
    {
    case West:
        snake_head_char = settings.head_west;
        break;
    case North:
        snake_head_char = settings.head_north;
        break;
    case East:
        snake_head_char = settings.head_east;
        break;
    case South:
        snake_head_char = settings.head_south;
        break;
    default:
        /* keep body char if direction is unknown */
        snake_head_char = settings.body_char;
        break;
    }
    pair<int, int> snake_head = snake->snake_head;
    map_array[snake_head.first][snake_head.second] = snake_head_char;
}

void SnakeMap::update_score(void)
{
    if (settings.hide_score)
        return;

    // Print the score centered above the map. We print one line with spaces so
    // the visual score appears centered relative to the MAP_WIDTH output.
    string score_str = "Score: " + to_string(snake->length);
    int map_display_width = MAP_WIDTH * 2 - 1; // each cell prints "C " except last
    int padding = 0;
    if ((int)score_str.length() < map_display_width)
    {
        padding = (map_display_width - (int)score_str.length()) / 2;
    }
    for (int i = 0; i < padding; ++i)
        cout << ' ';
    cout << score_str << endl;
}
