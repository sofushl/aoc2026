#include "../lib/parser.c"
#include <stdio.h>
#include <stdlib.h>

int main() {
  size_t numlen;
  int *numbers = parse("input", &numlen);
  int max_value = 0;

  for (size_t i = 0; i < numlen; i++) {
    if (numbers[i] > max_value) {
      max_value = numbers[i];
    }
  }

  size_t sizeslen = (size_t)max_value + 1;
  int sizes[sizeslen] = {};

  for (size_t i = 0; i < numlen; i++) {
    sizes[numbers[i]]++;
  }

  int s1_val = 0, s2_val = 0, s3_val = 0;
  int s1_ind = -1, s2_ind = -1, s3_ind = -1;

  for (size_t i = 0; i < sizeslen; i++) {
    if (sizes[i] > s1_val) {
      s3_val = s2_val;
      s3_ind = s2_ind;
      s2_val = s1_val;
      s2_ind = s1_ind;
      s1_val = sizes[i];
      s1_ind = (int)i;
    } else if (sizes[i] > s2_val) {
      s3_val = s2_val;
      s3_ind = s2_ind;
      s2_val = sizes[i];
      s2_ind = (int)i;
    } else if (sizes[i] > s3_val) {
      s3_val = sizes[i];
      s3_ind = (int)i;
    }
  }

  int maxproduct = s1_ind * s2_ind * s3_ind;

  for (size_t i = 0; i < sizeslen; i++) {
    if (sizes[i] == 0)
      continue;
    if (sizes[i] < s1_val) {
      s3_val = s2_val;
      s3_ind = s2_ind;
      s2_val = s1_val;
      s2_ind = s1_ind;
      s1_val = sizes[i];
      s1_ind = (int)i;
    } else if (sizes[i] < s2_val) {
      s3_val = s2_val;
      s3_ind = s2_ind;
      s2_val = sizes[i];
      s2_ind = (int)i;
    } else if (sizes[i] < s3_val) {
      s3_val = sizes[i];
      s3_ind = (int)i;
    }
  }

  int minproduct = s1_ind * s2_ind * s3_ind;

  printf("Max: %i\nMin: %i\n", maxproduct, minproduct);

  free(numbers);
  return 0;
}
