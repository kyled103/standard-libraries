#include <stdio.h>

#include "../include/llist.h"

int32_t sort_func(const void *a, const void *b) {
  int A = *(int *)a;
  int B = *(int *)b;

  return B - A;
}

int main() {
  LLIST list = llist_create(sizeof(int), 0);

  for (int i = 0; i < 21; i++) {
    llist_append(list, &i);
  }

  int a;
  LNODE node = llist_get_node(list, 11);
  llist_get_node_data(list, node, &a);
  printf("%d\n", a);

  llist_sort(list, sort_func);

  llist_get_node_data(list, node, &a);
  printf("%d\n", a);

  llist_destroy(&list, 0);
  return 0;
}
