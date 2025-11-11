#include "input.h"
#include <termios.h>
#include <unistd.h>
#include <bits/stdc++.h>
#include <string>
#include <stdio.h>
#include "runtime_config.h"

using namespace std;

struct termios t;

void input_enter_off()
{
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

void input_enter_on()
{
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag |= ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

enum Direction get_input()
{
    enum Direction result = Error;
    int c = getchar();
    if (c == EOF)
    {
        return Error;
    }

    // Handle arrow keys which are sent as escape sequences: ESC [ A/B/C/D
    if (c == 27) // ESC
    {
        int c2 = getchar();
        if (c2 == '[')
        {
            int c3 = getchar();
            switch (c3)
            {
            case 'A':
                return settings.invert_controls ? South : North; // up
            case 'B':
                return settings.invert_controls ? North : South; // down
            case 'C':
                return settings.invert_controls ? West : East; // right
            case 'D':
                return settings.invert_controls ? East : West; // left
            default:
                return Error;
            }
        }
        return Error;
    }

    // Accept wasd (lower and upper case)
    switch (c)
    {
    case 'a':
    case 'A':
        result = settings.invert_controls ? East : West;
        break;
    case 'w':
    case 'W':
        result = settings.invert_controls ? South : North;
        break;
    case 'd':
    case 'D':
        result = settings.invert_controls ? West : East;
        break;
    case 's':
    case 'S':
        result = settings.invert_controls ? North : South;
        break;
    default:
        result = Error;
        // avoid noisy logging in the input thread; only log printable chars
        if (isprint(c))
            cout << "Incorrect button clicked(" << static_cast<char>(c) << ")" << endl;
        break;
    }
    return result;
}

void input_init()
{
    
}
