#include "../lib/scanner.c"
#include <stdio.h>

const char order[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

int diff(char start, char end) {
  if (end <= start)
    end += 6;

  return end - start;
}

int main() {
  struct output output = scanner("input");

  int start = 0;
  int total = 0;
  int counts[6] = {};
  int end;
  for (size_t i = 0; i < output.size - 1; i++) {
    for (int j = 0; j < 6; j++) {
      if (order[j] == output.output[i]) {
        end = j;
        counts[j]++;
      }
    }

    total += diff(start, end);
    start = end;
  }

  printf("Original: %i\n", total);

  total = 0;
  int last = 0;
  int ind = 0;
  for (int i = 0; i < 6; i++) {
    ind = i * 5 % 6;
    if (counts[ind] == 0) {
      continue;
    }
    total += diff(last, ind);
    total += (counts[ind] - 1) * 6;
    last = ind;
  }

  printf("Reordered: %i\n", total);
  free(output.output);
}
