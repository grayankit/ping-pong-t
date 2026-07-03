#pragma once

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
  int width;
  bool alive;
};
