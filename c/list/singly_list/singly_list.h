#ifndef __SINGLY_LIST_H__
#define __SINGLY_LIST_H__

#include <stddef.h>
#include <stdbool.h>

// structures of node
typedef struct Node {
    void *data;
    struct Node *next;
} Node;

// structures of singly list
typedef struct SinglyList {
    struct Node *head;
    size_t length;
    size_t element_size;
} SinglyList;

bool singly_list_init(SinglyList *list, size_t element_size);

SinglyList *singly_list_create(size_t element_size);

static Node* node_create(const void *data, size_t element_size);

size_t singly_list_get_length(const SinglyList *list);

bool singly_list_insert(SinglyList *list, size_t index, const void *element);

bool singly_list_insert_at(SinglyList *list, Node *node, const void *element);

bool singly_list_remove(SinglyList *list, size_t index, void *element);

bool singly_list_remove_at(SinglyList *list, Node *node, void *element);

bool singly_list_find(const SinglyList *list, const void *element, size_t *index);

bool singly_list_get(const SinglyList *list, size_t index, void *element);

bool singly_list_set(SinglyList *list, size_t index, const void *element);

bool singly_list_destroy(SinglyList *list);


#endif