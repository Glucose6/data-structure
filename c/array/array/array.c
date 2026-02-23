#include <stddef.h>    // for: size_t
#include <stdlib.h>    // for: malloc calloc realloc free
#include <string.h>    // for: memcpy memmove memcmp
#include <stdbool.h>   // for: bool
#include "array.h"

/**
 * @brief: initializes an existing array on the stack
 * @param[in] array: pointer to the array to be initialized
 * @param[in] capacity: initial capacity of the array
 * @param[in] element_size: size of each element in the array
 * @return: true if initialization is successful, false otherwise
 */
bool array_init(Array *array, size_t capacity, size_t element_size){ 
    array->data = calloc(capacity, element_size);
    if (!array->data) return false;

    array->size = 0;
    array->capacity = capacity;
    array->element_size = element_size;
    return true;
}

/**
 * @brief: creates an new array on the heap
 * @param[in] capacity: initial capacity of the array
 * @param[in] element_size: size of each element in the array
 * @return: pointer to the created array, or NULL if memory allocation fails
 */
Array *array_create(size_t capacity, size_t element_size){
    Array *array = malloc(sizeof(Array));
    if (!array) return NULL;

    // allocate memory for the data and initialize it to zero
    array->data = calloc(capacity, element_size);
    if (!array->data){
        free(array);
        return NULL;
    }

    // initialize other members
    array->size = 0;
    array->capacity = capacity;
    array->element_size = element_size;
    return array;
}

/**
 * @brief: checks if the array is empty
 * @param[in] array: pointer to the array
 * @return: true if the array is empty, false otherwise
*/
bool array_is_empty(const Array *array){
    return array->size == 0;
}

/**
 * @brief: checks if the array is full
 * @param[in] array: pointer to the array
 * @return: true if the array is full, false otherwise
*/
bool array_is_full(const Array *array){
    return array->size == array->capacity;
}

/**
 * @brief: inserts an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] index: position where the element should be inserted
 * @param[in] element: pointer to the element to be inserted
 * @return: true if insertion is successful, false otherwise
 */
bool array_insert(Array *array, size_t index, void *element){
    if(!array || !element || index > array->size) return false;
    
    // resize the array if necessary
    if (array->size >= array->capacity) {
        void *new_data = realloc(array->data, array->capacity * 2 * array->element_size);
        if (!new_data) return false;
        array->data = new_data;
        array->capacity *= 2;
    }

    // move elements to make space for the new element if not inserting at the end
    if(index < array->size)
    memmove((void*)array->data + (index + 1) * array->element_size,
            (void*)array->data + index * array->element_size,
            (array->size - index) * array->element_size);
    
    // copy the new element into the array
    memcpy((void*)array->data + index * array->element_size, element, array->element_size);
    array->size++;
    return true;
}

/**
 * @brief: removes an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] index: position of the element to be removed
 * @return: true if removal is successful, false otherwise
*/
bool array_remove(Array *array, size_t index){ 
    if (!array || index >= array->size) return false;
    
    // move elements to fill the gap
    memmove((void*)array->data + index * array->element_size,
            (void*)array->data + (index + 1) * array->element_size,
            (array->size - index - 1) * array->element_size);
    
    array->size--;
    return true;
}

/**
 * @brief: finds the position of an element first appear in the array
 * @param[in] array: pointer to the array
 * @param[in] element: pointer to the element to be found
 * @param[out] index: pointer to store the index of the found element
 * @return: true if the element is found, false otherwise
*/
bool array_find(Array *array, void *element, size_t *index){
    if (!array || !element || !index) return false;

    // iterate through the array to find the element
    for (size_t i = 0; i < array->size; ++i){
        // compare the current element with the target element
        if (memcmp(array->data + i * array->element_size, element, array->element_size) == 0){
            *index = i;
            return true;
        }
    }

    return false;
}

/**
 * @brief: gets an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] index: position of the element to be retrieved
 * @param[out] element: pointer to store the retrieved element
 * @return: true if retrieval is successful, false otherwise
*/
bool array_get(Array *array, size_t index, void *element){ 
    if (!array || !element || index >= array->size) return false;

    // copy the element from the array
    memcpy(element, (void*)array->data + index * array->element_size, array->element_size);
    return true;
}

/**
 * @brief: sets an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] pos: position where the element should be set
 * @param[in] element: pointer to the element to be set
 * @return: true if setting is successful, false otherwise
*/
bool array_set(Array *array, size_t index, void *element){ 
    if (!array || !element || index >= array->size) return false;

    // copy the new element into the array
    memcpy((void*)array->data + index * array->element_size, element, array->element_size);
    return true;
}

/**
 * @brief: gets the size of the array
 * @param[in] array: pointer to the array
 * @return: size of the array
*/
size_t array_get_size(const Array *array){ 
    return array->size;
}

/**
 * @brief: destroys the array and frees allocated memory
 * @param[in] array: pointer to the array
 * @return: true if destruction is successful, false otherwise include NULL array
*/
bool array_destroy(Array *array){
    if (!array) return false;
    free(array->data);
    free(array);
    return true;
}
