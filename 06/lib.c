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
  int value, len, x, y, nodes[4];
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

int gen(int *id, Node *nodelist, int *index, int *count, int ***matrix) {
  Lines out = linescanner("input");

  *count = 0;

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

    int check = regist(num, *count, id, index);

    if (check) {
      this = (*count)++;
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

      int check = regist(num, *count, id, index);
      if (check) {
        nodelist[(*count)++].value = num;
      }

      nodelist[this].nodes[n] = num;
      if (breaking)
        break;
    }
    nodelist[this].len = n + 1;
  }

  *matrix = malloc(*count * sizeof *matrix);

  for (int i = 0; i < *count; i++) {
    (*matrix)[i] = calloc(*count, sizeof *(*matrix)[i]);

    for (int j = 0; j < *count; j++) {
      (*matrix)[i][j] = i == j ? 0 : INF;
    }
  }

  for (int i = 0; i < *count; i++) {
    Node node = nodelist[i];
    for (int j = 0; j < node.len; j++) {
      Node *con = &nodelist[index[node.nodes[j]]];
      int added = 0;
      for (int k = 0; k < (*con).len; k++) {
        if ((*con).nodes[k] == node.value) {
          added = 1;
        }
      }
      if (!added) {
        (*con).nodes[(*con).len++] = node.value;
      }

      (*matrix)[index[node.value]][index[(*con).value]] = 1;
      (*matrix)[index[(*con).value]][index[node.value]] = 1;
    }
  }

  freelines(out);
  return 0;
}
