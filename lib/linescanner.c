#include "scanner.c"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  size_t count;
  size_t *lens;
  char **line;
} Lines;

int isBreak(char c) { return c == '\n' || c == '\0'; }

Lines linescanner(char *input) {
  struct output data = scanner(input);

  size_t count = 0;
  for (size_t i = 0; i < data.size; i++)
    if (isBreak(data.output[i]))
      count++;
  if (data.size > 0 && !isBreak(data.output[data.size - 1]))
    count++;

  size_t *lens = malloc(count * sizeof *lens);
  char **lines = malloc(count * sizeof *lines);

  size_t start = 0, c = 0;
  for (size_t i = 0; i <= data.size; i++) {
    if (i == data.size || isBreak(data.output[i])) {
      if (i == data.size && i == start)
        break;
      size_t len = i - start;
      lines[c] = malloc(len + 1);
      memcpy(lines[c], data.output + start, len);
      lines[c][len] = '\0';
      lens[c] = len;
      c++;
      start = i + 1;
    }
  }

  free(data.output);
  return (Lines){count, lens, lines};
}

void freelines(Lines lines) {
  for (size_t i = 0; i < lines.count; i++)
    free(lines.line[i]);
  free(lines.line);
  free(lines.lens);
}
