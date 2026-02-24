#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
// #include <stdio.h>
#include "singly_list.h"

/**
 * @brief: initialize a singly list in stack
 * @param list[in]: pointer to the singly list
 * @param element_size[in]: size of each element
 * @return: true if success, false otherwise
 */
bool singly_list_init(SinglyList *list, size_t element_size){
    if(!list || element_size == 0) return false;

    list->head = NULL;
    list->length = 0;
    list->element_size = element_size;
    return true;
}

/**
 * @brief: create a singly list in heap
 * @param element_size[in]: size of each element
 * @return: pointer to the singly list, NULL if failed
 */
SinglyList *singly_list_create(size_t element_size){
    if(element_size == 0) return NULL;

    SinglyList *list = (SinglyList *)malloc(sizeof(SinglyList));
    if(!list) return NULL;

    list->head = NULL;
    list->length = 0;
    list->element_size = element_size;

    return list;
}

/**
 * @brief: create a node
 * @param element[in]: pointer to the element
 * @param element_size[in]: size of each element
 * @return: pointer to the node, NULL if failed
 */
static Node* node_create(const void *element, size_t element_size){
    Node *node = (Node *)malloc(sizeof(Node));
    if(!node) return NULL;

    node->data = malloc(element_size);
    if(!node->data){
        free(node);
        return NULL;
    }

    memcpy(node->data, element, element_size);
    node->next = NULL;
    return node;
}

/**
 * @brief: check whether the list is empty
 * @param list[in]: pointer to the singly list
 * @return: true if empty, false otherwise
 */
size_t singly_list_get_length(const SinglyList *list){
    return list->length;
}

/**
 * @brief: insert an element at the specified index
 * @param list[in]: pointer to the singly list
 * @param index[in]: index of the element to be inserted
 * @param element[in]: pointer to the element to be inserted
 * @return: true if success, false otherwise
 */
bool singly_list_insert(SinglyList *list, size_t index, const void *element){
    if(!list || index > list->length || !element) return false;
    Node *node_to_insert = node_create(element, list->element_size);

    // insert into the head of singly list
    if(index == 0) {
        node_to_insert->next = list->head;    // new node point to the original head
        list->head = node_to_insert;          // update the head node
    }
    else{
        Node *current = list->head;

        // find the before node of the insert position
        for(size_t i = 0; i < index - 1; i++){
            current = current->next;
        }

        node_to_insert->next = current->next;  // new node point to the next node of the current node
        current->next = node_to_insert;        // current node point to the new node
    }

    list->length++;
    return true;
}

/**
 * @brief: insert node after the node
 * @param list[in]: pointer to the singly list
 * @param node[in]: pointer to the node after which to insert
 * @param element[in]: pointer to the element to be inserted
 * @return: true if success, false otherwise
 * @note: this function can not check the node and list whether is the same one, please make sure they are not the same one
*/
bool singly_list_insert_at(SinglyList *list, Node *node, const void *element){
    if(!list || !node || !element) return false;
    Node *node_to_insert = node_create(element, list->element_size);

    node_to_insert->next = node->next;
    node->next = node_to_insert;
    list->length++;

    return true;
}

/**
 * @brief: remove an element at the specified index
 * @param list[in]: pointer to the singly list
 * @param index[in]: index of the element to be removed
 * @param element[out]: pointer to the element to be removed
 * @return: true if success, false otherwise
 */
bool singly_list_remove(SinglyList *list, size_t index, void *element){
    if(!list || index >= list->length || !element) return false;
    Node *node_to_remove;

    if(index == 0) {
        node_to_remove = list->head;
        memcpy(element, node_to_remove->data, list->element_size);
        list->head = list->head->next;
    }
    else{
        Node *current = list->head;
        // find the before node of the remove position
        for(size_t i = 0; i < index - 1; i++){
            current = current->next;
        }

        // check whether the index is valid
        if(!current->next) return false;

        // get the node to remove
        node_to_remove = current->next;
        memcpy(element, node_to_remove->data, list->element_size);
        current->next = current->next->next; 
    }
    free(node_to_remove->data);
    free(node_to_remove);
    list->length--;
    return true;
}

/**
 * @brief: remove node after the node
 * @param list[in]: pointer to the singly list
 * @param node[in]: pointer to the node before which to remove
 * @param element[in]: pointer to the element to be removed
 * @return: true if success, false otherwise
 * @note: this function can not check the node and list whether is the same one, please make sure they are not the same one
*/
bool singly_list_remove_at(SinglyList *list, Node *node, void* element){
    if(!list || !node || !element) return false;
    
    Node *node_to_remove = node->next;
    if(!node_to_remove) return false;
    
    memcpy(element, node_to_remove->data, list->element_size);
    node->next = node_to_remove->next;
    
    free(node_to_remove->data);
    free(node_to_remove);
    list->length--;
    return true;
}

/**
 * @brief: find an element in the list
 * @param list[in]: pointer to the singly list
 * @param element[in]: pointer to the element to be found
 * @param index[out]: pointer to the index of the element first to be found
 * @return: true if success, false otherwise
*/
bool singly_list_find(const SinglyList *list, const void *element, size_t *index){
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
** @brief: get an element from the list
** @param list[in]: pointer to the singly list
** @param index[in]: index of the element to be get
** @param element[out]: pointer to the element to be get
** @return: true if success, false otherwise
*/
bool singly_list_get(const SinglyList *list, size_t index, void *element){
    if(!list || index >= list->length) return false;
    Node *current = list->head;

    // traverse to the target node
    for(size_t i = 0; i < index; i++){
        current = current->next;
    }

    // only copy node->data instead of wholenode
    memcpy(element, current->data, list->element_size);
    return true;
}

/**
 * @brief: set an element in the list
 * @param list[in]: pointer to the singly list
 * @param index[in]: index of the element to be set
 * @param element[in]: pointer to the element to be set
 */
bool singly_list_set(SinglyList *list, size_t index, const void *element){
    if(!list || index >= list->length) return false;
    Node *current = list->head;

    // traverse to the target node
    for(size_t i = 0; i < index; i++){
        current = current->next;
    }
    memcpy(current->data, element, list->element_size);
    return true;
}

/**
 * @brief: destroy the list
 * @param list[in]: pointer to the singly list
 * @return: true if success, false otherwise
 */

bool singly_list_destroy(SinglyList *list){
    if(!list) return false;
    Node *current = list->head;
    Node *next;
    while(current){
        next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    free(list);
    return true;
}
