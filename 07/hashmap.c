#include <stdint.h>
#include <stdlib.h>
#include <sys/types.h>

typedef struct {
  uint32_t key;
  int value;
} Entry;

int get(uint32_t key, int capacity, Entry map[capacity]) {
  if (map[key % capacity].key == 0) {
    return map[0].value;
  }

  uint32_t hashkey = 0;
  uint8_t index, i = 0;
  while (key != hashkey) {
    index = key % capacity + i;
    hashkey = map[index].key;
    i++;
  }

  return map[index].value;
}

int set(uint32_t key, int value, int capacity, Entry map[capacity]) {
  Entry entry = {key, value};

  uint8_t i = 0, index = key % capacity;

  while (map[index].key != 0) {
    index = key % capacity + i;
    i++;
  }

  map[index] = entry;
  return 1;
}

Entry *init(int capacity, int nullreturn) {
  Entry *map = malloc(capacity * sizeof(Entry));
  if (map == NULL)
    return NULL;

  Entry entry = {0, nullreturn};
  for (uint8_t i = 0; i < capacity; i++) {
    map[i] = entry;
  }
  return map;
}
