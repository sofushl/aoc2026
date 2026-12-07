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

  nodelist[index[1]].x = 47;
  nodelist[index[1]].y = 30;
  nodelist[index[2]].x = 29;
  nodelist[index[2]].y = 59;
  nodelist[index[3]].x = 56;
  nodelist[index[3]].y = 35;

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
