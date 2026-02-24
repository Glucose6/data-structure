#include <string.h>
#include <stdlib.h>
#include "doubly_list.h"

/**
 * @brief: initialize the list existing in stack
 * @param list[in]: pointer to the doubly list
 * @param element_size[in]: size of each element in the list
 * @return: true if success, false otherwise
 */
bool doubly_list_init(DoublyList *list, size_t element_size){
    if(!list || element_size == 0) return false;

    list->head = NULL;
    list->tail = NULL;
    list->length = 0;
    list->element_size = element_size;
    return true;
}
/**
 * @brief: create a doubly list
 * @param element_size[in]: size of each element in the list
 * @return: pointer to the created list if success, NULL otherwise
 */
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
/**
 * @brief: create a node
 * @param data[in]: pointer to the data to be stored in the node
 * @param element_size[in]: size of each element in the list
 * @return: pointer to the created node if success, NULL otherwise
 */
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

/**
 * @brief: get the length of the list
 * @param list[in]: pointer to the doubly list
 * @return: length of the list
 */
size_t doubly_list_get_length(const DoublyList *list){
    return list->length;
}

/**
 * @brief: insert an element at the specified index
 * @param list[in]: pointer to the doubly list
 * @param index[in]: index at which to insert the element
 * @param element[in]: pointer to the element to be inserted
 * @return: true if success, false otherwise
 */
bool doubly_list_insert(DoublyList *list, size_t index, const void *element){
    if(!list || index > list->length || !element) return false;
    
    Node *node_to_insert = node_create(element, list->element_size);
    if(!node_to_insert) return false;

    if(index == 0){
        node_to_insert->next = list->head;             // new node point to the original head node
        // node_to_insert->prev = list->head->prev;    // default value is NULL
        if(list->head) list->head->prev = node_to_insert; 
        else list->tail = node_to_insert;              // update tail node
        list->head = node_to_insert;                   // update new head node
    } else {
        Node *current = list->head;

        for(size_t i = 0; i < index - 1; ++i){
            current = current->next;
        }

        // update new node's prev and next pointers
        node_to_insert->prev = current;
        node_to_insert->next = current->next;

        // update new node's next node's pointer
        if(current->next) current->next->prev = node_to_insert;
        else list->tail = node_to_insert;              // if list is empty, update tail node
        current->next = node_to_insert;
    }
    list->length++;
    return true;
}

/**
 * @brief: insert an element after the specified node
 * @param list[in]: pointer to the doubly list
 * @param node[in]: pointer to the node after which to insert the element
 * @param element[in]: pointer to the element to be inserted
 * @return: true if success, false otherwise
 * @note: this function can not check the node and list whether is the same one, please make sure they are not the same one
 */
bool doubly_list_insert_at(DoublyList *list, Node *node, const void *element){
    if(!list || !node || !element) return false;

    Node *node_to_insert = node_create(element, list->element_size);
    if(!node_to_insert) return false;

    // update new node's prev and next pointers
    node_to_insert->prev = node;
    node_to_insert->next = node->next;

    if(node->next) node->next->prev = node_to_insert;
    else list->tail = node_to_insert;              // if list is empty, update tail node
    node->next = node_to_insert;
    list->length++;
    return true;
}

/**
 * @brief: remove an element at the specified index
 * @param list[in]: pointer to the doubly list
 * @param index[in]: index of the element to be removed
 * @param element[out]: pointer to the element to be removed
 * @return: true if success, false otherwise
 */
bool doubly_list_remove(DoublyList *list, size_t index, void *element){
    if(!list || index >= list->length || !element) return false;

    Node *node_to_remove = list->head;

    if(index == 0){
        node_to_remove->next->prev = node_to_remove->prev;
        list->head = node_to_remove->next;
    } else {
        for(size_t i = 0; i < index; ++i){
            node_to_remove = node_to_remove->next;
        }
        node_to_remove->prev->next = node_to_remove->next;  // update prev node's next pointer
        if(node_to_remove->next) node_to_remove->next->prev = node_to_remove->prev;
        else list->tail = node_to_remove->prev;              // if list is empty, update tail node
    }

    memcpy(element, node_to_remove->data, list->element_size);
    free(node_to_remove->data);
    free(node_to_remove);
    list->length--;
    return true;
}

/**
 * @brief: remove an element after the specified node
 * @param list[in]: pointer to the doubly list
 * @param node[in]: pointer to the node before which to remove
 * @param element[in]: pointer to the element to be removed
 * @return: true if success, false otherwise
 * @note: this function can not check the node and list whether is the same one, please make sure they are not the same one
 */
bool doubly_list_remove_at(DoublyList *list, Node *node, void *element){
    if(!list || !node || !element) return false;

    Node *node_to_remove = node->next;
    if(!node_to_remove) return false;
    
    memcpy(element, node_to_remove->data, list->element_size);
    node->next = node_to_remove->next;
    if(node_to_remove->next) node_to_remove->next->prev = node;
    else list->tail = node;
    
    free(node_to_remove->data);
    free(node_to_remove);
    list->length--;
    return true;
}

/**
 * @brief: find an element in the list
 * @param list[in]: pointer to the doubly list
 * @param element[in]: pointer to the element to be found
 * @param index[out]: pointer to the index of the element first to be found
 * @return: true if success, false otherwise
 */
bool doubly_list_find(const DoublyList *list, const void *element, size_t *index){
    if(!list || !element || !index) return false;
    Node *current = list->head;

    for(size_t i = 0; i < list->length; i++){
        if(memcmp(current->data, element, list->element_size) == 0){
            *index = i;
            return true;
        }
        current = current->next;
    }

    return false;
}

/**
 * @brief: set an element at the specified index
 * @param list[in]: pointer to the doubly list
 * @param index[in]: index of the element to be set
 * @param element[in]: pointer to the element to be set
 * @return: true if success, false otherwise
 */
bool doubly_list_set(DoublyList *list, size_t index, const void *element){
    if(!list || !element || index >= list->length) return false;
    Node *current = list->head;

    for(size_t i = 0; i < index; ++i){
        current = current->next;
    }
    memcpy(current->data, element, list->element_size);
    return true;
}

/**
 * @brief: get an element from the list
 * @param list[in]: pointer to the doubly list
 * @param index[in]: index of the element to be get
 * @param element[out]: pointer to the element to be get
 * @return: true if success, false otherwise
 */
bool doubly_list_get(const DoublyList *list, size_t index, void *element){
    if(!list || !element || index >= list->length) return false;
    Node *current = list->head;

    for(size_t i = 0; i < index; ++i){
        current = current->next;
    }
    memcpy(element, current->data, list->element_size);
    return true;
}

/**
 * @brief: destroy the list
 * @param list[in]: pointer to the doubly list
 * @return: true if success, false otherwise
 */
bool doubly_list_destroy(DoublyList *list){
    if(!list) return false;

    Node *current = list->head;
    Node *next;
    while(current){
        next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->length = 0;
    return true;
}