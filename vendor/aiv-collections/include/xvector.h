#ifndef XVECTOR_H
#define XVECTOR_H

#include "xcom.h"

struct xvector_t {
    void** items;
    unsigned int count;
    int capacity;
};

typedef struct xvector_t xvector;

_EXPORT_ xvector* xvector_new();
_EXPORT_ void     xvector_destroy(xvector* *v);
_EXPORT_ xvector* xvector_new_cap(int capacity);
_EXPORT_ boolean  xvector_is_empty(xvector* v);
_EXPORT_ int      xvector_size(xvector* v);
_EXPORT_ int      xvector_capacity(xvector* v);
_EXPORT_ void     xvector_add(xvector* v, void* elem);
_EXPORT_ void*    xvector_at(xvector* v, int index);
_EXPORT_ void     xvector_resize(xvector* v, int capacity);
//void     xvector_set(xvector* v, int index, void* elem);
//void     xvector_add_all(xvector* v, xvector* other);
//void     xvector_remove_at(xvector* v, int index);
//void     xvector_insert_at(xvector* v, int index, void* elem);
//void*    xvector_find_one(...)
//xvector* xvector_find_all(...)
_EXPORT_ void     xvector_foreach(xvector* v, void (*action)(void* item));
_EXPORT_ void     xvector_sort_bubble(xvector* v, int (*comparator)(void* item1, void* item2));
_EXPORT_ void     xvector_sort_quick(xvector* v, int (*comparator)(void* item1, void* item2));

#endif //XVECTOR_H