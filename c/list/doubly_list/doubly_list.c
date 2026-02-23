#include <string.h>
#include <stdlib.h>
#include "doubly_list.h"

bool doubly_list_init(DoublyList *list, size_t element_size){
    if(!list || element_size == 0) return false;

    list->head = NULL;
    list->tail = NULL;
    list->length = 0;
    list->element_size = element_size;
    return true;
}

DoublyList *doubly_list_create(size_t element_size){
    if(element_size == 0) return NULL;
    DoublyList *list = malloc(sizeof(DoublyList));
    if(!list) return NULL;

    list->head = NULL;
    list->tail = NULL;
    list->length = 0;
    list->element_size = element_size;

    return list;
}

static Node* node_create(const void *data, size_t element_size){
    Node *node = malloc(sizeof(Node));
    if(!node) return NULL;

    node->data = malloc(element_size);
    if(!node->data){
        free(node);
        return NULL;
    }

    memcpy(node->data, data, element_size);
    node->prev = NULL;
    node->next = NULL;
    return node;
}

size_t doubly_list_get_length(const DoublyList *list){
    return list->length;
}

bool doubly_list_insert(DoublyList *list, size_t index, const void *element){
    if(!list || index > list->length || !element) return false;
    
    Node *node = node_create(element, list->element_size);
    if(!node) return false;

    // update new node prev and next pointers
    
}

bool doubly_list_insert_at(DoublyList *list, Node *node, const void *element){
    if(!list || !node || !element) return false;
    
    // create new node
    Node *new_node = node_create(element, list->element_size);
    if(!new_node) return false;

    // update new node prev and next pointers
    new_node->prev = node;
    new_node->next = node->next;

    // if not the tail node, update next node's prev pointer
    if(node->next) node->next->prev = new_node;
    // the node is tail node, update the tail node of the list
    else list->tail = new_node;
    
    // update node pointer
    node->next = new_node;

    list->length++;
    return true;
}

bool doubly_list_remove(DoublyList *list, size_t index);

bool doubly_list_find(const DoublyList *list, const void *element, size_t *index);

bool doubly_list_set(DoublyList *list, size_t index, const void *element);

bool doubly_list_get(const DoublyList *list, size_t index, void *element);

bool doubly_list_destroy(DoublyList *list);