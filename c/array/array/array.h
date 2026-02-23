#ifndef __ARRAY_H__
#define __ARRAY_H__

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    void *data;
    size_t size;
    size_t capacity;
    size_t element_size;
} Array;

/**
 * @brief: initializes an existing array
 * @param[in] array: pointer to the array to be initialized
 * @param[in] capacity: initial capacity of the array
 * @param[in] element_size: size of each element in the array
 * @return: true if initialization is successful, false otherwise
 */
bool array_init(Array *array, size_t capacity, size_t element_size);

/**
 * @brief: creates an new array
 * @param[in] capacity: initial capacity of the array
 * @param[in] element_size: size of each element in the array
 * @return: pointer to the created array, or NULL if memory allocation fails
 */
Array *array_create(size_t capacity, size_t element_size);

/**
 * @brief: checks if the array is empty
 * @param[in] array: pointer to the array
 * @return: true if the array is empty, false otherwise
*/
bool array_is_empty(const Array *array);
/**
 * @brief: checks if the array is full
 * @param[in] array: pointer to the array
 * @return: true if the array is full, false otherwise
*/
bool array_is_full(const Array *array);

/**
 * @brief: inserts an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] index: position where the element should be inserted
 * @param[in] element: pointer to the element to be inserted
 * @return: true if insertion is successful, false otherwise
 */
bool array_insert(Array *array, size_t index, void *element);

/**
 * @brief: removes an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] index: position of the element to be removed
 * @return: true if removal is successful, false otherwise
*/
bool array_remove(Array *array, size_t index);

/**
 * @brief: finds the position of an element first appear in the array
 * @param[in] array: pointer to the array
 * @param[in] element: pointer to the element to be found
 * @param[out] index: pointer to store the index of the found element
 * @return: true if the element is found, false otherwise
*/
bool array_find(Array *array, void *element, size_t *index);

/**
 * @brief: gets an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] index: position of the element to be retrieved
 * @param[out] element: pointer to store the retrieved element
 * @return: true if retrieval is successful, false otherwise
*/
bool array_get(Array *array, size_t index, void *element);

/**
 * @brief: sets an element at the specified position in the array
 * @param[in] array: pointer to the array
 * @param[in] index: position where the element should be set
 * @param[in] element: pointer to the element to be set
 * @return: true if setting is successful, false otherwise
*/
bool array_set(Array *array, size_t index, void *element);
/**
 * @brief: gets the size of the array
 * @param[in] array: pointer to the array
 * @return: size of the array
*/
size_t array_get_size(const Array *array);

/**
 * @brief: destroys the array and frees allocated memory
 * @param[in] array: pointer to the array
 * @return: true if destruction is successful, false otherwise include NULL array
*/
bool array_destroy(Array *array);


#endif