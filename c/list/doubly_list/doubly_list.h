#ifndef __DOUBLY_LIST_H__
#define __DOUBLY_LIST_H__ 

#include <stddef.h>
#include <stdbool.h>

typedef struct Node {
    void *data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct DoublyList {
    struct Node *head;
    struct Node *tail;
    size_t length;
    size_t element_size;
} DoublyList;

bool doubly_list_init(DoublyList *list, size_t element_size);

DoublyList *doubly_list_create(size_t element_size);

static Node* node_create(const void *data, size_t element_size);

size_t doubly_list_get_length(const DoublyList *list);

bool doubly_list_insert(DoublyList *list, size_t index, const void *element);

bool doubly_list_insert_at(DoublyList *list, Node *node, const void *element);

bool doubly_list_remove(DoublyList *list, size_t index, void *element);

bool doubly_list_remove_at(DoublyList *list, Node *node, void *element);

bool doubly_list_find(const DoublyList *list, const void *element, size_t *index);

bool doubly_list_set(DoublyList *list, size_t index, const void *element);

bool doubly_list_get(const DoublyList *list, size_t index, void *element);

bool doubly_list_destroy(DoublyList *list);

#endif  // end if __DOUBLY_LIST_H__