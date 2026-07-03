#include "input.h"
#include "objects.h"
#include "renderer.h"
#include <chrono>
#include <fcntl.h>
#include <iostream>
#include <thread>
#include <unistd.h>
int main() {
  const int HEIGHT = 40;
  const int WIDTH = 160;
  // Game Objects
  Ball ball{WIDTH / 2, HEIGHT / 2, 1, 1};
  Paddle paddle{WIDTH / 2, HEIGHT - 2, 11};

  // Seeding Bricks
  std::vector<Brick> bricks;
  for (int row = 0; row < 5; row++) {
    for (int col = 0; col < 10; col++) {
      bricks.push_back(
          {5 + col * 15, 2 + row * 2, 5, true}); // change brick width from here
    }
  }

  // Control Variables for game
  int step = 4; // How much the paddle will move
  int halfWidth = paddle.width / 2;

  enableRawMode();

  while (1) {
    std::cout << "\033[2J\033[H";
    drawBoard(ball, paddle, bricks, WIDTH, HEIGHT);
    // Paddle Movement Non blocking code
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) == 1) {
      if (c == 'q') {
        disableRawMode();
        std::cout << "\033[2J\033[H";
        return 0;
      }
      bool moved = false;
      if (c == 'a') {
        paddle.x -= step;
        moved = true;
      } else if (c == 'd') {
        paddle.x += step;
        moved = true;
      }
      if (moved) {
        if (paddle.x < halfWidth) {
          paddle.x = halfWidth;
        } else if (paddle.x > WIDTH - halfWidth - 1) {
          paddle.x = WIDTH - halfWidth - 1;
        }
      }
    }
    // Ball movement
    ball.x += ball.vx;
    ball.y += ball.vy;
    // Bounce from side walls
    if (ball.x <= 1 || ball.x >= WIDTH - 1) {
      ball.vx *= -1;
      if (ball.x <= 1)
        ball.x = 1;
      if (ball.x >= WIDTH - 2)
        ball.x = WIDTH - 2;
    }
    if (ball.y >= HEIGHT - 1) {
      break; // Game over
    }
    // Bounce from top wall
    if (ball.y <= 1) {
      ball.vy *= -1;
    }
    // for paddle intersect
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x - paddle.width / 2 &&
        ball.x <= paddle.x + paddle.width / 2) {
      ball.vy *= -1;
    }
    // Brick collision
    for (Brick &brick : bricks) {
      if (!brick.alive) {
        continue;
      }
      if (ball.y == brick.y && ball.x >= brick.x &&
          ball.x < brick.x + brick.width) {
        brick.alive = false;
        ball.vy *= -1;
        break;
      }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  disableRawMode();
  std::cout << "GAME OVER\n";
  return 0;
}
