#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include "array.h"

typedef struct {
    char* name;
    int age;
} Person;

int test1(){
    Array *array = array_create(10, sizeof(Person));
    if (!array) return 1;

    Person person = {"John", 20};
    array_insert(array, array_get_size(array), &person);  // push back
    person.name = "Jane";
    person.age = 21;
    array_insert(array, 0, &person);  // push front

    person.name = "Jim";
    person.age = 22;
    array_insert(array, array_get_size(array), &person);
    array_set(array, 0, &person);

    for (size_t i = 0; i < array_get_size(array); i++){
        Person person;
        array_get(array, i, &person);
        printf("Name: %s, Age: %d\n", person.name, person.age);
    }

    printf("---------------\n");

    array_remove(array, 0);

    for (size_t i = 0; i < array_get_size(array); i++){
        Person person;
        array_get(array, i, &person);
        printf("Name: %s, Age: %d\n", person.name, person.age);
    }

    array_destroy(array);
    return 0;
}

void test2(){ 
    Array array;
    int value = 1;
    array_init(&array, 10, sizeof(int));
    array_insert(&array, 0, &value);    // push back
    ++value;
    array_insert(&array, array_get_size(&array), &value);    // push back

    for (size_t i = 0; i < array_get_size(&array); i++){
        bool element = array_get(&array, i, &value);
        printf("%d\n", value);
    }
    // array_destroy(&array);  // array is local variable on the stack
}

int main(){ 
    test1();
    printf("---------------\n");
    test2();

    return 0;
}