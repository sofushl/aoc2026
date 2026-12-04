#include "../lib/scanner.c"
#include <stdio.h>
#include <stdlib.h>

int checkSquares(int py, int px, int h, int w, int map[h][w]) {
  int count = 0;
  if (h - py < w - px)
    for (int y = py + 1; y < h; y++) {
      if (map[y][px] == 1 && map[py][px + (y - py)] == 1 &&
          map[y][px + (y - py)] == 1)
        count++;
    }
  else
    for (int x = px + 1; x < w; x++) {
      if (map[py][x] == 1 && map[py + (x - px)][px] == 1 &&
          map[py + (x - px)][x] == 1)
        count++;
    }
  return count;
}

int checkAllSquares(int sy, int sx, int h, int w, int map[h][w]) {
  int count = 0;
  for (int y = 0; y < h - sy; y++) {
    for (int x = 1; x < w - sx; x++) {
      if (sy + x + y >= h || sx - y + x >= w || sx - y + x < 0 || sx - y < 0 ||
          sy + x >= h)
        continue;
      if (map[sy + y][sx + x] && map[sy + x + y][sx - y + x] &&
          map[sy + x][sx - y])
        count++;
    }
  }
  return count;
}
int main() {
  struct output data = scanner("input");

  int width = 1;
  while (data.output[width - 1] == '#' || data.output[width - 1] == '.') {
    width++;
  }

  int height = data.size / (width);

  width--;

  int map[height][width];

  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      char value = data.output[i * (width + 1) + j];
      map[i][j] = (value == '#');
    }
  }

  // for (int i = 0; i < height; i++) {
  //   for (int j = 0; j < width; j++) {
  //     printf("%i", map[i][j]);
  //   }
  //   printf("\n");
  // }

  int squareCount = 0;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      if (map[i][j] == 1) {
        squareCount += checkSquares(i, j, height, width, map);
      }
    }
  }
  printf("Count: %i\n", squareCount);

  squareCount = 0;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      if (map[i][j] == 1) {
        squareCount += checkAllSquares(i, j, height, width, map);
      }
    }
  }
  printf("Full count: %i\n", squareCount);
  free(data.output);
}
