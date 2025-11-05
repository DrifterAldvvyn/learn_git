#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>

using namespace std;

#define WIDTH 120
#define HEIGHT 60
#define WALL '#'
#define BALL 'O'
#define EMPTY_SPACE ' '

int main() {
  int x = 1, y = 1;
  int dx = 1, dy = 1;

  while (true) {
    // refresh the terminal window
    system("clear");

    // draw screen
    for (auto i = 0; i < HEIGHT; i++)
    {
        for (auto j = 0; j < WIDTH; j++)
        {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1)
                cout << WALL;
            else if (i == y && j == x)
                cout << BALL;
            else
                cout << EMPTY_SPACE;
        }
        cout << endl;
    }

    // move ball
    x += dx; y += dy;

    // bounce
    if (x <= 1 || x >= WIDTH - 2) dx = -dx;
    if (y <= 1 || y >= HEIGHT - 2) dy = -dy;

    this_thread::sleep_for(chrono::milliseconds(16));
  }

  return 0;
}