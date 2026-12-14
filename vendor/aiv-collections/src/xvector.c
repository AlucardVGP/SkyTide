#include "xvector.h"
#include <stdlib.h>
#include <stdio.h>

static void __xvector_handle_resize(xvector* v) {
    if (v->count == v->capacity) xvector_resize(v, v->capacity * 2); //Double the capacity
}

xvector* xvector_new() {
    return xvector_new_cap(10);
}

xvector* xvector_new_cap(int capacity) {
    int size = sizeof(void*);
    xvector* v = (xvector*)calloc(1, sizeof(xvector));
    v->items = calloc(capacity, size);
    v->count = 0;
    v->capacity = capacity;
    return v;
}
boolean xvector_is_empty(xvector* v) {
    //printf("%d\n", v->count == 0);
    return v->count == 0;
}

int xvector_size(xvector* v) {
    return v->count;
}

int xvector_capacity(xvector* v) {
    return v->capacity;
}

void xvector_add(xvector* v, void* elem) {
    __xvector_handle_resize(v);
    int currIndex = v->count;
    v->items[currIndex] = elem;
    v->count++;
}

void* xvector_at(xvector* v, int index) {
    if (index < 0) return NULL;
    if (index >= v->count) return NULL;
    return v->items[index];
}

void xvector_resize(xvector* v, int capacity) {
    v->items = realloc(v->items, capacity * sizeof(void*));
    v->capacity = capacity;
}

void xvector_destroy(xvector** v) {
    free((*v)->items);
    free(*v);
    *v = NULL;
}

/*
    scambio ← true
    while scambio do
        scambio ← false
        for i ← 0 to length(A)-2  do
        if A[i] > A[i+1] then
            swap( A[i], A[i+1] )
            scambio ← true
    */
void xvector_sort_bubble(xvector* vect, int (*comparator)(void* item1, void* item2)) {
    boolean has_swap = true;
    while (has_swap) {
        has_swap = false;
        for (size_t i = 0; i < vect->count - 1; i++) {
            void* curr = xvector_at(vect, i);
            void* next = xvector_at(vect, i + 1);
            int res = comparator(curr, next);
            if (res > 0) {
                void* temp = curr;
                vect->items[i] = next;
                vect->items[i + 1] = temp;
                has_swap = true;
            }
        }
    }
}

static int __xvector_partition(xvector* vect, int (*comparator)(void* item1, void* item2), int startIndex, int endIndex) {
    int pivotIndex = startIndex;
    int leftIndex = startIndex;
    int rightIndex = endIndex;

    void* item = NULL;
    void* pivot = NULL;
    while (leftIndex < rightIndex) {
        //Moving pivot to right
        boolean itemIsGTE = true;
        while (itemIsGTE && pivotIndex < rightIndex) {
            item = xvector_at(vect, rightIndex);
            pivot = xvector_at(vect, pivotIndex);
            itemIsGTE = (comparator(item, pivot) != -1);
            if (itemIsGTE) rightIndex--; //finche trovo numeri <= di pivot, continuo a cercare
        }

        if (pivotIndex != rightIndex) {
            vect->items[pivotIndex] = item;
            vect->items[rightIndex] = pivot;
            pivotIndex = rightIndex;
        }

        if (leftIndex == rightIndex) break;

        //Moving pivot to left
        boolean itemIsLTE = true;
        while (itemIsLTE && pivotIndex > leftIndex) {
            item = xvector_at(vect, leftIndex);
            pivot = xvector_at(vect, pivotIndex);
            itemIsLTE = (comparator(item, pivot) != 1);
            if (itemIsLTE) leftIndex++;
        }

        if (pivotIndex != leftIndex) {
            vect->items[pivotIndex] = item;
            vect->items[leftIndex] = pivot;
            pivotIndex = leftIndex;
        }
    }
    return pivotIndex;
}

static void __xvector_quicksort_recurs(xvector* vect, int (*comparator)(void* item1, void* item2), int startIndex, int endIndex) {
    if (startIndex >= endIndex) return;
    int pivotIndex = __xvector_partition(vect, comparator, startIndex, endIndex);  //find pivot and put it in right position
    __xvector_quicksort_recurs(vect, comparator, startIndex, pivotIndex - 1);      //sort left array
    __xvector_quicksort_recurs(vect, comparator, pivotIndex + 1, endIndex);        //sort left array
}

void xvector_sort_quick(xvector* vect, int (*comparator)(void* item1, void* item2)) {
    __xvector_quicksort_recurs(vect, comparator, 0, vect->count - 1);
}

void xvector_foreach(xvector* vect, void (*action)(void* item)) {
    for (size_t i = 0; i < vect->count; i++)
    {
        action(vect->items[i]);
    }
}