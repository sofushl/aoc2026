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

int main() {
  struct output data = scanner("input");

  int count = 1;

  for (size_t i = 0, j = 0; i < data.size; i++) {
    if (isBreak(data.output[i])) {
      count++;
    }
  }

  struct node nodelist[count] = {};
  size_t i = 0, j = 0, num = 0;
  while (j < data.size) {
    i = j;
    while (data.output[j] != '-') {
      j++;
      if (j >= data.size)
        break;
    }
    if (j >= data.size)
      break;
    int len = j - i, k = 0;
    j++;
    char string[len + 1];
    while (k < len) {
      string[k++] = data.output[i++];
    }
    string[len] = '\0';
    struct node process = {};
    process.value = numerify(string);
    for (int n = 0, m = 0; m < 4 * 5; m++) {
      if (j >= data.size || isBreak(data.output[j]))
        break;
      i = j;
      for (int l = 0; l < 4; l++) {
        if (data.output[j] == ',' ||
            isBreak(data.output[j++] || isBreak(data.output[j])))
          break;
      }
      int len = j - i, k = 0;
      j++;
      char string[len + 1];
      while (k < len) {
        string[k++] = data.output[i++];
      }
      string[len] = '\0';
      process.nodes[n++] = numerify(string);
      process.len = n;
    }
    nodelist[num++] = process;
  }

  for (int i = 0; i < count; i++) {
    printf("%i: ", nodelist[i].value);
    for (int j = 0; j < nodelist[i].len; j++) {
      printf("%i ", nodelist[i].nodes[j]);
    }
    printf("\n");
  }

  free(data.output);
}
