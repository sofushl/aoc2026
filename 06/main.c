#include "../lib/parser.c"
#include "../lib/scanner.c"
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int isBreak(char c) { return c == '\n' || c == '\0'; }

struct node {
  int value;
  int len;
  int nodes[4];
};

int regist(int id, int ind, int len, int idlist[len], int *index) {
  for (int i = 0; i < ind; i++) {
    if (idlist[i] == id)
      return 0;
  }
  idlist[ind] = id;
  index[id] = ind;
  return 1;
}

int main() {
  struct output data = scanner("input");

  int count = 1;

  for (size_t i = 0; i < data.size; i++) {
    if (isBreak(data.output[i])) {
      count++;
    }
  }

  int linelens[count] = {};

  for (size_t i = 0, j = 1, c = 0; i < data.size; i++, j++) {
    if (isBreak(data.output[i])) {
      linelens[c] = j;
      j = 0;
      c++;
    }
  }

  int id[count] = {};
  struct node nodelist[count] = {};
  int index[] = {};

  for (int i = 0, tot = 0, ind; i < count; i++) {
    char line[linelens[i]] = {};
    for (int j = 0; j < linelens[i]; j++, tot++) {
      line[j] = data.output[tot];
    }
    int j = 0;

    while (line[j] != '-') {
      j++;
    }

    int last = j;

    char numc[j];

    for (int k = 0; k < j; k++) {
      numc[k] = line[k];
    };

    int num = numerify(numc);

    regist(num, ind, count, id, index);

    for (int n = 0; n < 4; n++) {
      while (line[j] != ',') {
        j++;
      }

      char numc[j - last];

      for (int k = 0; k < j - last; k++) {
        numc[k] = line[k];
      };

      int num = numerify(numc);

      regist(num, j, count, id, index);

      nodelist[i].nodes[n] = num;
    }
  }

  const matrix : number[][] = [];

  for (let i = 0; i < len; i++) {
    matrix[i] = [];

    for (let j = 0; j < len; j++) {
      matrix[i][j] = i == = j ? 0 : Infinity;
    }
  }

  for (const[from, values] of nodelist) {
    for (const to of values) {
      if (from == = to)
        continue;

      matrix[index[from]][index[to]] = 1;
      matrix[index[to]][index[from]] = 1;
    }
  }

  free(data.output);
}
