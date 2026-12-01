#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

char integers[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
int numeric(char c) {
  for (int i = 0; i < 10; i++) {
    if (c == integers[i])
      return i;
  }
  return 10;
}

int *parse(const char *filename, size_t *length) {
  FILE *file = fopen(filename, "r");

  int numerify;
  size_t index = 0;
  *length = 1;
  char line[256];
  int *numbers = malloc(sizeof(int));

  if (file == NULL) {
    perror(filename);
    *length = 0;
    return numbers;
  }

  while (fgets(line, sizeof line, file) != NULL) {
    int num = 0;
    for (int i = 0; line[i] != '\0'; i++) {
      numerify = numeric(line[i]);
      if (numerify < 10) {
        num = num * 10 + numerify;
      }
    }
    if (*length <= index) {
      *length = *length * 2;
      numbers = realloc(numbers, *length * sizeof(int));
    }
    numbers[index] = num;
    index++;
  }
  fclose(file);
  *length = index;
  return numbers;
}
