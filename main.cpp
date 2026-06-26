#include <chrono>
#include <fcntl.h>
#include <iostream>
#include <termios.h>
#include <thread>
#include <unistd.h>
struct termios orig_termios;
void enableRawMode() {
  tcgetattr(STDIN_FILENO, &orig_termios);
  struct termios raw = orig_termios;
  raw.c_lflag &= ~(ICANON | ECHO);
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}
void disableRawMode() { tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); }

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

  enableRawMode();

  while (1) {
    std::cout << "\033[2J\033[H";
    drawBoard(ball.x, ball.y, paddleX, paddleY, WIDTH, HEIGHT);
    // Paddle Movement Non blocking code
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) == 1) {
      if (c == 'q') {
        disableRawMode();
        std::cout << "\033[2J\033[H";
        return 0;
      }
      bool moved = false;
      int step = 4; // How much the paddle will move
      if (c == 'a') {
        paddleX -= step;
        moved = true;
      } else if (c == 'd') {
        paddleX += step;
        moved = true;
      }
      if (moved) {
        if (paddleX < 5) {
          paddleX = 5;
        } else if (paddleX > WIDTH - 6) {
          paddleX = WIDTH - 6;
        }
      }
    }
    // Ball movement
    ball.x += ball.vx;
    ball.y += ball.vy;
    // for wall intersect
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
      ball.vx *= -1;
      if (ball.x <= 0)
        ball.x = 0;
      if (ball.x >= WIDTH - 1)
        ball.x = WIDTH - 1;
    }
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
      ball.vy *= -1;
    }
    // for paddle intersect
    else if (ball.y == paddleY - 1 && ball.x >= paddleX - 5 &&
             ball.x <= paddleX + 5) {
      ball.vy *= -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  disableRawMode();
  return 0;
}
