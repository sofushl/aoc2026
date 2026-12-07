#include "../lib/linescanner.c"
#include "../lib/parser.c"
#include <limits.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 2027

#define INF (INT_MAX / 2)

typedef struct {
  int value;
  int len;
  int nodes[4];
} Node;

int regist(int idin, int count, int id[SIZE], int index[SIZE]) {
  for (int i = 0; i < count; i++) {
    if (id[i] == idin)
      return 0;
  }
  id[count] = idin;
  index[idin] = count;
  return 1;
}

int **floyd_warshall(int **W, int n) {

  int **D = malloc(n * sizeof *D);
  for (int i = 0; i < n; i++) {
    D[i] = malloc(n * sizeof *D[i]);
    memcpy(D[i], W[i], n * sizeof *D[i]);
  }
  for (int k = 0; k < n; k++) {
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        int alt = D[i][k] + D[k][j];
        if (alt < D[i][j])
          D[i][j] = alt;
      }
    }
  }

  return D;
}

int main() {
  Lines out = linescanner("input");

  int *id = malloc(sizeof(*id) * SIZE);
  Node *nodelist = calloc(SIZE, sizeof(Node));
  int *index = malloc(sizeof(*index) * SIZE);
  int count = 0;
  int last, this;

  for (size_t i = 0; i < out.count; i++) {
    char *line = out.line[i];
    int j = 0;

    while (line[j] != '-') {
      j++;
    }

    last = j++ + 1;

    char numc[last + 1];

    memcpy(numc, line, last);
    numc[j] = '\0';

    int num = numerify(numc);

    int check = regist(num, count, id, index);

    if (check) {
      this = count++;
    } else
      this = index[num];

    nodelist[this].value = num;

    int n, breaking = 0;
    for (n = 0; n < 4; n++) {
      while (line[j] != ',') {
        if (isBreak(line[j])) {
          breaking = 1;
          break;
        }

        j++;
      }

      int len = j - last;
      char numc[len + 1];
      memcpy(numc, line + last, len);
      last = j++ + 1;
      numc[len] = '\0';

      int num = numerify(numc);
      if (num == 0)
        break;

      int check = regist(num, count, id, index);
      if (check) {
        nodelist[count++].value = num;
      }

      nodelist[this].nodes[n] = num;
      if (breaking)
        break;
    }
    nodelist[this].len = n + 1;
  }

  int **matrix = malloc(count * sizeof *matrix);
  for (int i = 0; i < count; i++) {
    matrix[i] = calloc(count, sizeof *matrix[i]);

    for (int j = 0; j < count; j++) {
      matrix[i][j] = i == j ? 0 : INF;
    }
  }

  for (int i = 0; i < count; i++) {
    Node node = nodelist[i];
    for (int j = 0; j < node.len; j++) {
      if (node.nodes[j] == node.value)
        continue;

      matrix[index[node.value]][index[node.nodes[j]]] = 1;
      matrix[index[node.nodes[j]]][index[node.value]] = 1;
    }
  }

  int **dist = floyd_warshall(matrix, count);

  long *sums = malloc(count * sizeof *sums);

  for (int i = 0; i < count; i++) {
    long sum = 0;
    for (int j = 0; j < count; j++) {
      sum += dist[i][j];
    }
    sums[i] = sum;
  }

  int minval = INF;
  int minind;
  for (int i = 0; i < count; i++) {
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
  for (int i = 0; i < count; i++) {
    free(matrix[i]);
    free(dist[i]);
  }
  free(dist);
  free(matrix);
  freelines(out);
}
