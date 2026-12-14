#define DYNARRAY_T int
#define DYNARRAY_IMPL 1
#include "dynarray.h"
#include <assert.h>
#include <stdio.h>

void test_append_nothing() {
  struct dynarray_int da = {0};
  da = append_int(da, (int[]){1}, 0);
  assert(da.len == 0);
  assert(da.cap == 0);
  assert(da.array == NULL);
}

void test_append_one_to_empty() {
  struct dynarray_int da = {0};
  da = append_int(da, (int[]){42}, 1);
  assert(da.len == 1);
  assert(da.cap == 8);
  assert(da.array[0] == 42);
}

void test_append_without_realloc() {
  struct dynarray_int da = {0};
  da = append_int(da, (int[]){42}, 1);
  da = append_int(da, (int[]){100}, 1);
  assert(da.len == 2);
  assert(da.cap == 8);
  assert(da.array[0] == 42);
  assert(da.array[1] == 100);
}

void test_fill_cap() {
  struct dynarray_int da = {0};
  da = append_int(da, (int[]){1, 2, 3, 4, 5, 6, 7, 8}, 8);
  assert(da.len == 8);
  assert(da.cap == 8);
  assert(da.array[0] == 1);
  assert(da.array[1] == 2);
  assert(da.array[7] == 8);
}

void test_fill_and_grow() {
  struct dynarray_int da = {0};
  da = append_int(da, (int[]){1, 2, 3, 4, 5, 6, 7, 8}, 8);
  da = append_int(da, (int[]){100}, 1);
  assert(da.len == 9);
  assert(da.cap == 16);
  assert(da.array[0] == 1);
  assert(da.array[1] == 2);
  assert(da.array[7] == 8);
  assert(da.array[8] == 100);
}

int main(void) {
  test_append_nothing();
  test_append_one_to_empty();
  test_append_without_realloc();
  test_fill_cap();
  test_fill_and_grow();
}
