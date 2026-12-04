#include "../lib/scanner.c"
#include <stdio.h>
#include <stdlib.h>

int checkValid(int m, char ins[m], int n, char code[n]) {
  for (int i = 0; i < n; i++) {
    if (code[i] != ins[i % m] && code[i] != '?') {
      return 0;
    };
  }
  return 1;
}

int instructions(int n, char code[n]) {
  for (int i = 1; i <= n; i++) {
    char ins[i] = {};
    for (int k = 0; k < i; k++) {
      ins[k] = '?';
    }
    for (int j = 0; j < n; j++) {
      if (code[j] == '?')
        continue;
      if (ins[j % i] == '?')
        ins[j % i] = code[j];
      else if (ins[j % i] != code[j])
        break;
    }
    if (checkValid(i, ins, n, code)) {
      return i;
    }
  }
  perror(code);
  return 0;
}

int main() {
  struct output data = scanner("input");

  char **barcodes = NULL;
  int *sizes = NULL;
  int count = 0;
  size_t total = 0;
  while (total < data.size) {
    char **tmp = realloc(barcodes, (count + 1) * sizeof *barcodes);
    barcodes = tmp;
    barcodes[count] = NULL;
    int j = 0;
    char *s = realloc(barcodes[count], 1);
    while (data.output[total] != '\n' && data.output[total] != '\0') {
      char *t = realloc(s, j + 2);
      s = t;
      s[j++] = data.output[total++];
    }
    int *sz = realloc(sizes, (count + 1) * sizeof *barcodes);
    sizes = sz;
    sizes[count] = j;
    s[j] = '\0';
    barcodes[count++] = s;
    total++;
  }

  int tot = 0;
  int num;
  for (int i = 0; i < count; i++) {
    num = instructions(sizes[i], barcodes[i]);
    printf("%s: %i\n", barcodes[i], num);
    tot += num;
  }

  printf("Total: %i\n", tot);

  char bigBarcode[data.size];
  int bigsize = 0;
  for (size_t i = 0; i < data.size; i++) {
    if (data.output[i] != '\n' && data.output[i] != '\0') {
      bigBarcode[bigsize++] = data.output[i];
    }
  }
  printf("Big total: %i\n", instructions(count, bigBarcode));

  for (int k = 0; k < count; k++)
    free(barcodes[k]);
  free(barcodes);
  free(sizes);
  free(data.output);
}
