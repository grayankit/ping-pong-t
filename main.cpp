#include <chrono>
#include <fcntl.h>
#include <iostream>
#include <termios.h>
#include <thread>
#include <unistd.h>
#include <vector>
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

struct Paddle {
  int x;
  int y;
  int width;
};

struct Brick {
  int x;
  int y;
  bool alive;
};

void drawBoard(const Ball &ball, const Paddle &paddle,
               const std::vector<Brick> &bricks, int width, int height) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (x == ball.x && y == ball.y) {
        std::cout << 'O';
      } else if (y == paddle.y && (x >= paddle.x - 5 && x <= paddle.x + 5)) {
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
int main() {
  const int HEIGHT = 40;
  const int WIDTH = 160;
  // Game Objects
  Ball ball{WIDTH / 2, HEIGHT / 2, 1, 1};
  Paddle paddle{WIDTH / 2, HEIGHT - 2, 11};

  // Bricks
  std::vector<Brick> bricks;
  for (int row = 0; row < 5; row++) {
    for (int col = 0; col < 10; col++) {
      bricks.push_back({5 + col * 15, 2 + row * 2, true});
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
    for (Brick &brick : bricks) {
      if (!brick.alive) {
        continue;
      }
      if (ball.y == brick.y && ball.x >= brick.x && ball.x < brick.x + 5) {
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
