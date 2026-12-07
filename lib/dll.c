#include <stddef.h>
#include <stdlib.h>

typedef struct el {
  struct el *prev, *next;
  int value;
} Element;

Element **initDll(int value) {
  Element **list = malloc(2 * sizeof *list);
  Element *node = malloc(sizeof *node);

  *node = (Element){.prev = NULL, .next = NULL, .value = value};

  list[0] = node;
  list[1] = node;
  return list;
}

void push(int value, Element **list) {
  Element *node = malloc(sizeof *node);
  *node = (Element){.prev = list[1], .next = NULL, .value = value};

  if (list[1])
    list[1]->next = node;
  else
    list[0] = node;
  list[1] = node;
}

int pop(Element **list) {
  int ret = list[1]->value;
  Element *old = list[1];
  list[1] = list[1]->prev;
  if (list[1])
    list[1]->next = NULL;
  else
    list[0] = NULL;
  free(old);
  return ret;
}

void unshift(int value, Element **list) {
  Element *node = malloc(sizeof *node);
  *node = (Element){.prev = NULL, .next = list[0], .value = value};

  if (list[0])
    list[0]->prev = node;
  else
    list[1] = node;
  list[0] = node;
}

int shift(Element **list) {
  int ret = list[0]->value;
  Element *old = list[0];
  list[0] = list[0]->next;
  if (list[0])
    list[0]->prev = NULL;
  else
    list[1] = NULL;
  free(old);
  return ret;
}

void terminate(Element **list) {
  while (list[0])
    shift(list);
  free(list);
}

int empty(Element **list) { return list[0] == NULL; }

int contains(int value, Element **list) {
  for (Element *e = list[0]; e != NULL; e = e->next)
    if (e->value == value)
      return 1;
  return 0;
}
