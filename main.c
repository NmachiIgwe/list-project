#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

int main() {
  printf("Running basic tests for linked list implementation...\n\n");

  list_t *mylist = list_alloc();

  // Test: adding to front
  list_add_to_front(mylist, 10);
  list_add_to_front(mylist, 20);
  list_add_to_front(mylist, 30);
  char *s1 = listToString(mylist);
  if (strcmp("30->20->10->NULL", s1) != 0)
    printf("list_add_to_front : FAILED\n");
  free(s1);

  // Test: adding to back
  list_add_to_back(mylist, 40);
  char *s2 = listToString(mylist);
  if (strcmp("30->20->10->40->NULL", s2) != 0)
    printf("list_add_to_back : FAILED\n");
  free(s2);

  // Test: length
  if (list_length(mylist) != 4)
    printf("list_length : FAILED\n");

  // Test: get element at index
  if (list_get_elem_at(mylist, 2) != 20)
    printf("list_get_elem_at : FAILED\n");

  // Test: get index of
  if (list_get_index_of(mylist, 40) != 4)
    printf("list_get_index_of : FAILED\n");

  // Test: remove from front
  list_remove_from_front(mylist); // removes 30
  char *s3 = listToString(mylist);
  if (strcmp("20->10->40->NULL", s3) != 0)
    printf("list_remove_from_front : FAILED\n");
  free(s3);

  // Test: remove from back
  list_remove_from_back(mylist); // removes 40
  char *s4 = listToString(mylist);
  if (strcmp("20->10->NULL", s4) != 0)
    printf("list_remove_from_back : FAILED\n");
  free(s4);

  // Test: add at index
  list_add_at_index(mylist, 25, 2);
  char *s5 = listToString(mylist);
  if (strcmp("20->25->10->NULL", s5) != 0)
    printf("list_add_at_index : FAILED\n");
  free(s5);

  // Test: remove at index
  list_remove_at_index(mylist, 2);
  char *s6 = listToString(mylist);
  if (strcmp("20->10->NULL", s6) != 0)
    printf("list_remove_at_index : FAILED\n");
  free(s6);

  // Test: membership
  if (!list_is_in(mylist, 20))
    printf("list_is_in : FAILED\n");
  if (list_is_in(mylist, 999))
    printf("list_is_in(nonexistent) : FAILED\n");

  list_free(mylist);
  printf("\n✅ All basic tests completed.\n");
  return 0;
}
