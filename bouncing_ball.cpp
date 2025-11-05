#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>

using namespace std;

#define WIDTH       120
#define HEIGHT      60
#define WALL        '#'
#define BALL        'O'
#define EMPTY_SPACE ' '
#define MAX_SPEED   8

class Ball{
  int x, y, dx, dy;

public:
  Ball() {
    x  = rand() % (WIDTH - 2); y  = rand() % (HEIGHT - 2);
    dx = 1; dy = 1; 
  }

  void move() {
    // move
    x += dx; y += dy;
    
    //speed fall off
    if (abs(dx) > 1) dx += (dx > 0 ? -1 : 1);
    if (abs(dy) > 1) dy += (dy > 0 ? -1 : 1);

    // bounce
    if (x <= 1 || x >= WIDTH - 2)  dx = MAX_SPEED * (dx > 0 ? -1 : 1);
    if (y <= 1 || y >= HEIGHT - 2) dy = MAX_SPEED * (dy > 0 ? -1 : 1);
  }

  void draw() const {
    cout << "\033[" << y + 1 << ";" << x + 1 << "H" << BALL;
  }
};

int main() {
  srand(time(nullptr));

  Ball ball1, ball2;

  while (true) {
    // refresh the terminal window
    system("clear");
    // hide cursor
    cout << "\033[?25l";

    // draw screen
    string frame;
    frame.reserve((WIDTH + 1) * HEIGHT);
    for (auto i = 0; i < HEIGHT; i++) {
      for (auto j = 0; j < WIDTH; j++) {
        frame += (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) ? WALL : EMPTY_SPACE;
        }
        frame += '\n';
    }
    cout << frame;

    // update balls
    ball1.move();
    ball2.move();
    ball1.draw();
    ball2.draw();

    cout.flush();

    this_thread::sleep_for(chrono::milliseconds(33));
  }

  return 0;
}