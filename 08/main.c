#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEED "cnksbfmp\0"
#define START 1315
#define LEN 16

void passcode(long start) {
  long required = start + LEN;
  long len = 8, size = 8;
  char *passcode = strdup(SEED);
  long sublen = 1;

  while (len < required) {
    for (long i = sublen - 1; i > -1; i--) {
      if (size <= len + sublen + 2) {
        passcode = realloc(passcode, 2 * size);
        size *= 2;
      }
      passcode[len] = passcode[sublen - 1 + i];
      len++;
    }
    passcode[len] = '\0';
    sublen++;
  }

  char password[LEN + 1] = {};
  for (long i = 0; i < LEN; i++) {
    password[i] = passcode[start + i - 1];
  }
  password[LEN] = '\0';

  printf("Password: %s\n", password);

  free(passcode);
}

int main() {
  printf("Part 1:\n");
  passcode(START);
  printf("Part 2:\n");
  // This clearly did not work, try allocationg 100TB
  passcode(START + 100000000000000);
}
