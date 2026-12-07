#include "lib.c"
#include <limits.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
  int *id = malloc(sizeof(*id) * SIZE);
  Node *nodelist = calloc(SIZE, sizeof(Node));
  int *index = malloc(sizeof(*index) * SIZE);
  int *count = malloc(sizeof(int));
  int ***matrix = malloc(8);
  gen(id, nodelist, index, count, matrix);

  int **dist = floyd_warshall(*matrix, *count);

  long *sums = malloc(*count * sizeof *sums);

  for (int i = 0; i < *count; i++) {
    long sum = 0;
    for (int j = 0; j < *count; j++) {
      sum += dist[i][j];
    }
    sums[i] = sum;
  }

  int minval = INF;
  int minind;
  for (int i = 0; i < *count; i++) {
    if (sums[i] < minval) {
      minval = sums[i];
      minind = i;
    }
  }

  int answer = id[minind];

  printf("Center: %i\n", answer);

  free(nodelist);
  free(index);
  free(id);
  free(sums);
  for (int i = 0; i < *count; i++) {
    free((*matrix)[i]);
    free(dist[i]);
  }
  free(count);
  free(*matrix);
  free(dist);
  free(matrix);
}
