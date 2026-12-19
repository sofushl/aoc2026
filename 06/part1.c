#include "lib.c"
#include <limits.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static void floyd_flat(int *D, int n) {
  for (int k = 0; k < n; k++) {
    const int *restrict dk = D + (size_t)k * n;
    for (int i = 0; i < n; i++) {
      if (i == k)
        continue;
      int *restrict di = D + (size_t)i * n;
      int dik = di[k];
      if (dik >= INF)
        continue;
      for (int j = 0; j < n; j++) {
        int alt = dik + dk[j];
        if (alt < di[j])
          di[j] = alt;
      }
    }
  }
}

int main() {
  int *id = malloc(sizeof(*id) * SIZE);
  Node *nodelist = calloc(SIZE, sizeof(Node));
  int *index = malloc(sizeof(*index) * SIZE);
  int *count = malloc(sizeof(int));
  int ***matrix = malloc(8);
  gen(id, nodelist, index, count, matrix);

  int n = *count;
  int *dist = malloc((size_t)n * n * sizeof *dist);
  for (int i = 0; i < n; i++) {
    memcpy(dist + (size_t)i * n, (*matrix)[i], n * sizeof *dist);
  }
  floyd_flat(dist, n);

  long *sums = malloc(*count * sizeof *sums);

  for (int i = 0; i < *count; i++) {
    long sum = 0;
    for (int j = 0; j < *count; j++) {
      sum += dist[(size_t)i * n + j];
    }
    sums[i] = sum;
  }

  int minval = INF;
  int minind = 0;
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
  }
  free(count);
  free(*matrix);
  free(dist);
  free(matrix);
}
