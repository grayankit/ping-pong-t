#include <chrono>
#include <fcntl.h>
#include <iostream>
#include <termios.h>
#include <thread>
#include <unistd.h>
struct Ball {
  int x;
  int y;
  int vx;
  int vy;
};
void drawBoard(int ballx, int bally, int paddleX, int paddleY, int width,
               int height) {

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (x == ballx && y == bally) {
        std::cout << 'O';
      } else if (y == paddleY && (x >= paddleX - 5 && x <= paddleX + 5)) {
        std::cout << '=';
      } else if (y == 0 || y == height - 1) {
        std::cout << '#';
      } else {
        std::cout << ' ';
      }
    }
    std::cout << '\n';
  }
}
int main() {
  const int HEIGHT = 40;
  const int WIDTH = 160;
  Ball ball{WIDTH / 2, HEIGHT / 2, 1, 1};
  int paddleX = WIDTH / 2;
  int paddleY = HEIGHT - 2;
  while (1) {
    std::cout << "\033[2J\033[H";
    drawBoard(ball.x, ball.y, paddleX, paddleY, WIDTH, HEIGHT);
    ball.x += ball.vx;
    ball.y += ball.vy;
    // for wall intersect
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
      ball.vx *= -1;
    }
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
      ball.vy *= -1;
    }
    // for paddle intersect
    else if (ball.y == paddleY - 1 && ball.x >= paddleX - 5 &&
             ball.x <= paddleX + 5) {
      ball.vy *= -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(25));
  }
  return 0;
}
