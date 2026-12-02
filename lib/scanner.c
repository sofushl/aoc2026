#include <stdio.h>
#include <stdlib.h>

struct output {
  char *output;
  size_t size;
};

struct output scanner(const char *filename) {
  FILE *file = fopen(filename, "r");

  struct output output = {};
  if (file == NULL) {
    perror(filename);
    return output;
  }

  fseek(file, 0, SEEK_END);
  size_t size = ftell(file);
  rewind(file);

  char *buf = malloc(size);
  size_t bytes = fread(buf, 1, size, file);

  buf[bytes] = '\0';
  fclose(file);

  output.output = buf;
  output.size = size;

  return output;
}
