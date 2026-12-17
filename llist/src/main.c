#include <stdio.h>

#include "../include/llist.h"

int main() {
  LLIST list = llist_create(sizeof(int), 0);

  int a = 10;
  llist_append(list, &a);

  llist_get_data(list, 0, &a);
  printf("%d\n", a);

  LNODE node = llist_get_node(list, 0);
  a = 20;
  llist_edit_node(list, node, &a);

  llist_get_data(list, 0, &a);
  printf("%d\n", a);

  llist_destroy(&list, 0);
  return 0;
}
