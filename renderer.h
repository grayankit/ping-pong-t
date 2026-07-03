#pragma once

#include "objects.h"
#include <vector>
void drawBoard(const Ball &ball, const Paddle &paddle,
               const std::vector<Brick> &bricks, int width, int height);
