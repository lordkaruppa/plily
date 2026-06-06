#define _POSIX_C_SOURCE 200809L   // Enables declarations for POSIX functions and symbols

#include <stdlib.h>
#include <string.h>

#include "list.h"
#include "common.h"

// ================================================
// Forward declarations (what this module provides)
// ================================================
static element_t* get(PLList *self, int index);

static bool append(PLList *self, etype_t etype, void *value);

static bool insert(PLList *self, int index, etype_t etype, void *value);

static element_t* pop(PLList *self);

static bool pll_remove(PLList *self, etype_t etype, void *value);

static bool remove_at(PLList *self, int index);

static bool replace(PLList *self, int index, etype_t etype, void *value);

static int pll_index(PLList *self, etype_t etype, void *value);

static void reverse(PLList *self);

static size_t length(PLList *self);

static bool is_empty(PLList *self);

// UTILITY FUNCTION
static element_t* new_element(etype_t etype, void *value);

static bool resize(PLList *self);

static void free_element(element_t *element);



// ============================================
// Public API
// ============================================
PLList* pllist_init(void) {
  PLList *lst = calloc(1, sizeof(PLList));
  if (!lst) return NULL;

  // Initialize the array member
  lst->arr = calloc(INITIAL_CAPACITY, sizeof(element_t *));
  if (!lst->arr) { free(lst); return NULL; }

  // Initialize other members of PLList
  lst->capacity = INITIAL_CAPACITY;
  lst->size = 0;

  // Initialize function pointers
  lst->get = get;
  lst->append = append;
  lst->insert = insert;
  lst->pop = pop;
  lst->remove = pll_remove;
  lst->remove_at = remove_at;
  lst->replace = replace;
  lst->index = pll_index;
  lst->reverse = reverse;
  lst->length = length;
  lst->is_empty = is_empty;

  return lst;
}


void pllist_free(PLList **self) {
  if (!self || !(*self)) return;

  for (size_t i = 0; i < (*self)->size; i++) {
    free_element( (*self)->arr[i] );
  }

  free( (*self)->arr );     // free the array of element_t pointers
  free( *self );            // free the PLList struct

  *self = NULL;             // set the reference to NULL
}


// ============================================
// Core Functions Implementation
// ============================================
static element_t* get(PLList *self, int index) {
  if (!self || index < 0 || (size_t)index >= self->size) return NULL;

  return self->arr[index];
}


static bool append(PLList *self, etype_t etype, void *value) {
  if (!self || !value) return false;

  // check if the array is full, then resize the arr member
  if ((self->size == self->capacity) && !resize(self)) return false;

  // allocate an element_t struct
  element_t *element = new_element(etype, value);
  if (!element) return false;

  // as size is initialize to 0 at start, it always points to empty space
  self->arr[self->size++] = element;
  return true;
}


static bool insert(PLList *self, int index, etype_t etype, void *value) {
  if (!self || !value || index < 0) return false;

  // 1. If index is equal to or greater than size, then append it
  if ( (size_t)index > self->size ) return append(self, etype, value);

  // 2. Resize the array if it's full
  if ((self->capacity == self->size + 1) && !resize(self)) return false;

  // 3. Create a new element
  element_t *new_element = new_element(etype, value);
  if (!new_element) return false;

  // 4. Move the elements to right starting from index position
  for (size_t i = self->size; i > (size_t)index; i--) {
    self->arr[i] = self->arr[i - 1];
  }

  // 5. Insert the value at index position
  self->arr[index] = new_element;

  self->size++;
  return true;
}


static element_t* pop(PLList *self) {
  if (!self || self->size == 0) return NULL;

  // caller is expected to free the memory of element_t
  return self->arr[--self->size];
}


static size_t length(PLList *self) {
  return (!self ? 0 : self->size);
}


static bool is_empty(PLList *self) {
  return (!self ? true : self->size == 0);
}

// ============================================
// Util Functions Implementation
// ============================================
static bool resize(PLList *self) {
  if (!self || (self->size < self->capacity) ) return false;

  size_t new_capacity = self->capacity * 2;

  element_t **new_arr = realloc(self->arr, new_capacity * sizeof(element_t *));
  if (!new_arr) return false;

  self->arr = new_arr;
  self->capacity = new_capacity;
  return true;
}


static element_t* new_element(etype_t etype, void *value) {
  if (!value) return NULL;

  element_t *element = calloc(1, sizeof(element_t));
  if (!element) return NULL;

  switch (etype) {
    case INT: element->value.ival = *(int *)value; break;
    case DOUBLE: element->value.dval = *(double *)value; break;
    case STR: {
      element->value.sval = strdup((char *)value);
      if (!element->value.sval) {
        free(element);
        return NULL;
      }
      break;
    }
    default: return NULL;
  }

  element->etype = etype;
  return element;
}


static void free_element(element_t *element) {
  if (!element) return;

  // free the memory allocated for string
  if (element->etype == STR) free(element->value.sval);

  free(element);
}
