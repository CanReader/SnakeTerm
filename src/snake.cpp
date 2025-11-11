#include "snake.h"
#include <pthread.h>
#include <iostream>
#include <vector>
#include <utility>
#include "snake_map.h"
#include "macros.h"
#include "runtime_config.h"

using namespace std;

void *input_thread_work(void *arg)
{
    struct Snake *snake = (struct Snake *)arg;
    while (true)
    {
        enum Direction direction = get_input();
        snake->update_next_direction(direction);
    }
}

Snake::Snake(void)
{
    direction = East;
    next_direction = direction;
    food_eaten = false;
    is_dead = false;
    length = INITIAL_SNAKE_LENGTH;
    clear_snake_world();
    initialize_snake();
    sem_init(&snake_sema, 0, 1);
    input_thread_running = true;
    pthread_create(&input_thread, NULL, input_thread_work, this);
}

void Snake::start_input_thread()
{
    if (input_thread_running)
        return;
    input_thread_running = true;
    pthread_create(&input_thread, NULL, input_thread_work, this);
}

void Snake::stop_input_thread()
{
    if (!input_thread_running)
        return;
    /* cancel the thread (getchar is a cancellation point), then join */
    pthread_cancel(input_thread);
    pthread_join(input_thread, NULL);
    input_thread_running = false;
}

void Snake::reset()
{
    /* stop input handling while resetting */
    stop_input_thread();
    sem_wait(&this->snake_sema);
    direction = East;
    next_direction = direction;
    food_eaten = false;
    is_dead = false;
    length = INITIAL_SNAKE_LENGTH;
    snake_parts.clear();
    clear_snake_world();
    initialize_snake();
    sem_post(&this->snake_sema);
    /* restart input thread */
    start_input_thread();
}

void Snake::update_direction(enum Direction direction)
{
    sem_wait(&this->snake_sema);
    switch (direction)
    {
    case West:
        if (this->direction != East)
        {
            this->direction = direction;
        }
        break;
    case North:
        if (this->direction != South)
        {
            this->direction = direction;
        }
        break;
    case East:
        if (this->direction != West)
        {
            this->direction = direction;
        }
        break;
    case South:
        if (this->direction != North)
        {
            this->direction = direction;
        }
        break;
    }
    sem_post(&this->snake_sema);
}

void Snake::update_next_direction(enum Direction direction)
{
    this->next_direction = direction;
}

enum Direction Snake::get_direction(void)
{
    enum Direction result = East;
    sem_wait(&this->snake_sema);
    result = this->direction;
    sem_post(&this->snake_sema);
    return result;
}

void Snake::validate_direction(void)
{
    if (next_direction != Error)
    {
        update_direction(next_direction);
    }
}

void Snake::update_movement(void)
{
    pair<int, int> movement_part;
    enum Direction direction = get_direction();
    switch (direction)
    {
    case West:
        movement_part = make_pair(snake_head.first, snake_head.second - 1);
        break;
    case North:
        movement_part = make_pair(snake_head.first - 1, snake_head.second);
        break;
    case East:
        movement_part = make_pair(snake_head.first, snake_head.second + 1);
        break;
    case South:
        movement_part = make_pair(snake_head.first + 1, snake_head.second);
        break;
    default:
        /* If an unexpected value is present (Error), keep the head in place */
        movement_part = snake_head;
        break;
    }

    // If wrap-around behavior is enabled, map the movement to the opposite edge
    if (settings.wrap_borders)
    {
        // wrap row
        if (movement_part.first < 0)
            movement_part.first = (MAP_HEIGHT + (movement_part.first % MAP_HEIGHT)) % MAP_HEIGHT;
        else if (movement_part.first >= MAP_HEIGHT)
            movement_part.first = movement_part.first % MAP_HEIGHT;

        // wrap column
        if (movement_part.second < 0)
            movement_part.second = (MAP_WIDTH + (movement_part.second % MAP_WIDTH)) % MAP_WIDTH;
        else if (movement_part.second >= MAP_WIDTH)
            movement_part.second = movement_part.second % MAP_WIDTH;
    }

    snake_head = movement_part;
    snake_parts.push_back(movement_part);
    food_eaten = snake_head.first == snake_food.first && snake_head.second == snake_food.second;
    if (food_eaten)
    {
        length++;
    }
    else
    {
        pair<int, int> tail = snake_parts.front();
        snake_world_array[tail.first][tail.second]--;
        snake_parts.erase(snake_parts.begin());
    }
    int head_value = ++snake_world_array[snake_head.first][snake_head.second];
    if (head_value > 1)
    {
        is_dead = true;
    }
}

void Snake::set_snake_food(pair<int, int> snake_food)
{
    this->snake_food = snake_food;
}

void Snake::clear_snake_world(void)
{
    for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            snake_world_array[i][j] = 0;
        }
    }
}

void Snake::initialize_snake(void)
{
    for (int i = 0; i < INITIAL_SNAKE_LENGTH; i++)
    {
        pair<int, int> snake_part = make_pair(MAP_HEIGHT / 2, MAP_WIDTH / 2 - (INITIAL_SNAKE_LENGTH / 2) + i);
        snake_parts.push_back(snake_part);
        snake_world_array[snake_part.first][snake_part.second] = 1;
    }
    snake_head = snake_parts[snake_parts.size() - 1];
}
