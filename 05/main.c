//[/3] [7] [*9] [0->1] [9] [*6] [bksp] [1->9] [oct]

#include <stdio.h>
#include <stdlib.h>
int div3(int n) { return n / 3; }
int app7(int n) { return n * 10 + 7; }
int mul9(int n) { return n * 9; }
int exh0_1(int n) {
  char buf[12];
  snprintf(buf, sizeof buf, "%d", n);
  for (int i = 0; i < 12; i++) {
    if (buf[i] == '0') {
      buf[i] = '1';
    }
  }
  return atoi(buf);
}
int app9(int n) { return n * 10 + 9; }
int mul6(int n) { return n * 6; }
int bksp(int n) { return n / 10; }
int exh1_9(int n) {
  char buf[12];
  snprintf(buf, sizeof buf, "%d", n);
  for (int i = 0; i < 12; i++) {
    if (buf[i] == '1') {
      buf[i] = '9';
    }
  }
  return atoi(buf);
}
int oct(int n) {
  int result = 0, place = 1;
  while (n > 0) {
    result += (n & 7) * place;
    place *= 10;
    n >>= 3;
  }
  return result;
}

// Radix sort from my Practise-repo
void radix_sort(int n, int a[n]) {
  int buckets[16][n];
  for (int pos = 0; pos < 8; pos++) {
    int count[16] = {0};
    for (int i = 0; i < n; i++) {
      int digit = ((unsigned int)a[i] >> (4 * pos)) & 15;

      buckets[digit][count[digit]] = a[i];
      count[digit]++;
    }
    int x = 0;
    for (int i = 0; i < 16; i++) {
      for (int c = 0; c < count[i]; c++) {
        a[x] = buckets[i][c];
        x++;
      }
    }
  }
}

int main(void) {
  int (*ops[])(int) = {div3, app7, mul9, exh0_1, app9, mul6, bksp, exh1_9, oct};

  int *reachable = malloc(4);
  reachable[0] = 0;
  int found = 1;
  int space = 1;

  for (int i = 0; i < 9; i++) {
    if (space <= found + 1) {
      space *= 2;
      reachable = realloc(reachable, space * 4);
    }
    reachable[found++] = ops[i](0);
  }

  for (int i = 0; i < 9; i++) {
    int n = ops[i](0);
    for (int i = 0; i < 9; i++) {
      int m = ops[i](n);
      if (space <= found + 1) {
        space *= 2;
        reachable = realloc(reachable, space * 4);
      }
      reachable[found++] = m;
    }
  }

  for (int i = 0; i < 9; i++) {
    int n = ops[i](0);
    for (int i = 0; i < 9; i++) {
      int k = ops[i](n);
      for (int i = 0; i < 9; i++) {
        int m = ops[i](k);
        if (space <= found + 1) {
          space *= 2;
          reachable = realloc(reachable, space * 4);
        }
        reachable[found++] = m;
      }
    }
  }

  radix_sort(found, reachable);

  int sum = 0;
  for (int i = 0; i < found - 1; i++) {
    if (reachable[i + 1] != reachable[i]) {
      sum += reachable[i + 1];
    }
  }

  printf("Sum: %i\n", sum);

  free(reachable);
  return 0;
}
