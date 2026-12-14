/*
  dynarray.h - simple dynamic array (aka vector) library. Inspired by Go.
 */

#ifndef DYNARRAY_T
#error                                                                         \
    "DYNARRAY_T must be defined before including dynarray.h. Example: #define DYNARRAY_T int"
#endif

#ifndef DYNARRAY_H
#define DYNARRAY_H

// construct a type-suffixed name using DYNARRAY_T
#define SUFFIX_IMPL(name, suffix) name##_##suffix
#define SUFFIX(name, suffix) SUFFIX_IMPL(name, suffix)
#define GENERIC(name) SUFFIX(name, DYNARRAY_T)

#ifndef DYNARRAY_ASSERT
#include <assert.h>
#define DYNARRAY_ASSERT assert
#endif

#ifndef DYNARRAY_REALLOC
#include <stdlib.h>
#define DYNARRAY_REALLOC realloc
#define DYNARRAY_FREE free
#endif

#ifdef __cplusplus
extern "C" {
#endif

/********************/
/* TYPE DEFINITIONS */
/********************/

// zero value is ready to use, allocations are lazy on append
struct GENERIC(dynarray) {
  size_t len; // number of stored elements
  size_t cap; // array capacity in number of elements
  DYNARRAY_T *array;
};

struct GENERIC(dynarray) GENERIC(append)(struct GENERIC(dynarray) da,
                                         const DYNARRAY_T *items, size_t count);

#ifdef __cplusplus
}
#endif

#endif // DYNARRAY_H

#ifdef DYNARRAY_IMPL

/******************/
/* IMPLEMENTATION */
/******************/

struct GENERIC(dynarray)
    GENERIC(append)(struct GENERIC(dynarray) da, const DYNARRAY_T *items,
                    size_t count) {

  // if noop append, return immediately
  if (count == 0) {
    return da;
  }

  // if empty, allocate place for 8 items
  size_t new_cap = da.cap ? da.cap : 8;
  while (count > (new_cap - da.len)) {
    new_cap = new_cap << 1; // * 2 until new elements can fit
  }
  if (new_cap != da.cap) {
    da.array = DYNARRAY_REALLOC(da.array, new_cap * sizeof(DYNARRAY_T));
  }
  da.cap = new_cap;

  // actual append loop
  // TODO: think about replacing it with memcpy
  for (size_t i = 0; i < count; i++) {
    da.array[da.len + i] = items[i];
  }
  da.len += count;

  return da;
}

#endif // DYNARRAY_IMPL

#undef DYNARRAY_T
#undef SUFFIX_IMPL
#undef SUFFIX
#undef GENERIC
