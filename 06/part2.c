#include "../lib/dll.c"
#include "lib.c"
#include <limits.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define SIDE 41 // same as sqrt(*count)

#define X1 47
#define Y1 30
#define X2 29
#define Y2 59
#define X3 56
#define Y3 35

int *bfs(int start, int index[SIZE], Node nodelist[SIZE], int count) {
  int *dist = malloc(count * 4);
  for (int i = 0; i < count; i++) {
    dist[i] = -1;
  }
  dist[start] = 0;
  Element **queue = initDll(start);
  while (!empty(queue)) {
    int u = shift(queue);
    Node U = nodelist[u];
    for (int i = 0; i < U.len; i++) {
      int v = index[U.nodes[i]];
      if (dist[v] > -1)
        continue;
      dist[v] = dist[u] + 1;
      push(v, queue);
    }
  }
  terminate(queue);
  return dist;
}

void unfold(int index[], Node nodelist[], int count) {
  int A = -1;
  for (int i = 0; i < count; i++)
    if (nodelist[i].len == 2) {
      A = i;
      break;
    }

  int *dA = bfs(A, index, nodelist, count);

  int B = -1;
  for (int i = 0; i < count; i++)
    if (nodelist[i].len == 2 && dA[i] == SIDE - 1) {
      B = i;
      break;
    }

  int *dB = bfs(B, index, nodelist, count);

  for (int i = 0; i < count; i++) {
    nodelist[i].x = (dA[i] - dB[i] + SIDE - 1) / 2;
    nodelist[i].y = (dA[i] + dB[i] - (SIDE - 1)) / 2;
  }

  free(dA);
  free(dB);
}

int main() {
  int *id = malloc(sizeof(*id) * SIZE);
  Node *nodelist = calloc(SIZE, sizeof(Node));
  int *index = malloc(sizeof(*index) * SIZE);
  int *count = malloc(sizeof(int));
  int ***matrix = malloc(8);
  gen(id, nodelist, index, count, matrix);

  unfold(index, nodelist, *count);

  Node node1 = nodelist[index[1]];
  Node node2 = nodelist[index[2]];
  Node node3 = nodelist[index[3]];
  Node node = nodelist[index[2026]];

  int t2x = X2 - X1;
  int t2y = Y2 - Y1;
  int t3x = X3 - X1;
  int t3y = Y3 - Y1;

  int d2x = node2.x - node1.x;
  int d2y = node2.y - node1.y;
  int d3x = node3.x - node1.x;
  int d3y = node3.y - node1.y;

  int det = d2x * d3y - d2y * d3x;

  int a = (t2x * d3y - d2y * t3x) / det;
  int b = (d2x * t3x - t2x * d3x) / det;
  int c = (t2y * d3y - d2y * t3y) / det;
  int d = (d2x * t3y - t2y * d3x) / det;

  int dx = node.x - node1.x;
  int dy = node.y - node1.y;

  int outx = X1 + a * dx + b * dy;
  int outy = Y1 + c * dx + d * dy;

  printf("%i,%i\n", outx, outy);

  free(nodelist);
  free(index);
  free(id);
  for (int i = 0; i < *count; i++) {
    free((*matrix)[i]);
  }
  free(count);
  free(*matrix);
  free(matrix);
}
