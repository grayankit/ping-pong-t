#include "renderer.h"
#include <iostream>

void drawBoard(const Ball &ball, const Paddle &paddle,
               const std::vector<Brick> &bricks, int width, int height) {
  int halfWidth = paddle.width / 2;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (x == ball.x && y == ball.y) {
        std::cout << 'O';
      } else if (y == paddle.y &&
                 (x >= paddle.x - halfWidth && x <= paddle.x + halfWidth)) {
        std::cout << '=';
      } else if (y == 0 || y == height - 1 || x == 0 || x == width - 1) {
        std::cout << '#';
      } else {
        bool isBrick = false;
        for (const Brick &brick : bricks) {
          if (brick.alive && y == brick.y && x >= brick.x && x < brick.x + 5) {
            isBrick = true;
            break;
          }
        }
        if (isBrick) {
          std::cout << '=';
        } else {
          std::cout << ' ';
        }
      }
    }
    std::cout << '\n';
  }
}
