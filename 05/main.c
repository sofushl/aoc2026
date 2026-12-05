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

void getReachable(int n, int opnum, int (*ops[opnum])(int), int **reachable,
                  int *space, int *found, int depth) {
  for (int i = 0; i < opnum; i++) {
    if (*found >= *space) {
      *space *= 2;
      int *tmp = realloc(*reachable, *space * sizeof **reachable);
      if (!tmp)
        abort();
      *reachable = tmp;
    }
    int m = ops[i](n);
    (*reachable)[(*found)++] = m;
    if (depth > 0) {
      getReachable(m, opnum, ops, reachable, space, found, depth - 1);
    }
  }
}

void getReachableBottomless(int n, int opnum, int (*ops[opnum])(int),
                            int **reachable, int *space, int *found) {
  for (int i = 0; i < opnum; i++) {
    if (*found >= *space) {
      *space *= 2;
      int *tmp = realloc(*reachable, *space * sizeof **reachable);
      if (!tmp)
        abort();
      *reachable = tmp;
    }
    int m = ops[i](n);
    if (m <= 9999) {
      int skip = 1;
      for (int j = 0; j < *found; j++) {
        if ((*reachable)[j] == m) {
          skip = 0;
          break;
        }
      }
      if (skip) {
        (*reachable)[(*found)++] = m;
        getReachableBottomless(m, opnum, ops, reachable, space, found);
      }
    }
  }
}

int main(void) {
  int (*ops[])(int) = {div3, app7, mul9, exh0_1, app9, mul6, bksp, exh1_9, oct};

  int *reachable = malloc(4);
  reachable[0] = 0;
  int found = 1, space = 1;

  getReachable(0, 9, ops, &reachable, &space, &found, 2);
  radix_sort(found, reachable);

  int sum = 0;
  for (int i = 0; i < found - 1; i++) {
    if (reachable[i + 1] != reachable[i]) {
      sum += reachable[i + 1];
    }
  }

  printf("Sum 3 press: %i\n", sum);

  reachable[0] = 0;
  found = 1;

  getReachableBottomless(0, 9, ops, &reachable, &space, &found);
  radix_sort(found, reachable);

  sum = 0;
  for (int i = 0; i < found - 1; i++) {
    if (reachable[i + 1] != reachable[i]) {
      sum += reachable[i + 1];
    }
  }

  printf("Sum bottomless: %i\n", sum);

  free(reachable);
  return 0;
}
