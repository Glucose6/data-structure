#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "singly_list.h"

typedef struct Person {
    char* name;
    int age;
} Person;

int test1(){
    SinglyList *list = singly_list_create(sizeof(Person));
    if(!list) return -1;

    Person p1 = {"zhangsan", 18};
    Person p2 = {"lisi", 20};
    Person p3 = {"wangwu", 22};
    Person p4 = {"shenliu", 24};
    Person p;

    printf("test1() started\n");
    printf("---------------------\n");

    singly_list_insert(list, 0, &p1);
    singly_list_insert(list, singly_list_get_length(list), &p2);
    singly_list_insert(list, singly_list_get_length(list), &p3);

    assert(singly_list_get_length(list) == 3);
    singly_list_get(list, 0, &p);
    assert(strcmp(p.name, p1.name) == 0 && p1.age == p.age);
    singly_list_get(list, 1, &p);
    assert(strcmp(p.name, p2.name) == 0 && p2.age == p.age);
    singly_list_get(list, 2, &p);
    assert(strcmp(p.name, p3.name) == 0 && p3.age == p.age);

    // insert p4 after the list->head
    singly_list_insert_at(list, list->head, &p4);
    assert(singly_list_get_length(list) == 4);
    singly_list_get(list, 1, &p);
    assert(p4.name == p.name && p4.age == p.age);

    for(size_t i = 0; i < singly_list_get_length(list); ++i){
        singly_list_get(list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }
    printf("---------------------\n");

    printf("singly_list_insert() and singly_list_insert_at() test passed\n\n");

    // update the first element to p4
    singly_list_set(list, 0, &p4);
    assert(singly_list_get_length(list) == 4);
    singly_list_get(list, 0, &p);
    assert(p4.name == p.name && p4.age == p.age);

    printf("---------------------\n");
    for(size_t i = 0; i < singly_list_get_length(list); ++i){
        singly_list_get(list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("singly_list_set() and singly_list_get() test passed\n\n");

    // remove the second element and the element is p4
    singly_list_remove(list, 1, &p);
    assert(singly_list_get_length(list) == 3);
    assert(p4.name == p.name && p4.age == p.age);

    // remove the second element and the element is p2
    singly_list_remove_at(list, list->head, &p);
    assert(singly_list_get_length(list) == 2);
    assert(p2.name == p.name && p2.age == p.age);

    printf("---------------------\n");
    for(size_t i = 0; i < singly_list_get_length(list); i++){
        singly_list_get(list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("singly_list_remove() and singly_list_remove_at() test passed\n\n");

    assert(singly_list_destroy(list) == true);
}

void test2(){
    SinglyList list;
    singly_list_init(&list, sizeof(Person));
    Person p1 = {"zhangsan", 18};
    Person p2 = {"lisi", 19};
    Person p3 = {"wangwu", 20};
    Person p4 = {"zhaoliu", 21};
    Person p;

    printf("test2() started\n");

    singly_list_insert(&list, 0, &p1);
    singly_list_insert(&list, 0, &p2);
    singly_list_insert_at(&list, list.head, &p3);
    assert(singly_list_get_length(&list) == 3);
    singly_list_get(&list, 0, &p);
    assert(p2.name == p.name && p2.age == p.age);
    singly_list_get(&list, 1, &p);
    assert(p3.name == p.name && p3.age == p.age);
    singly_list_get(&list, singly_list_get_length(&list) - 1, &p);
    assert(p1.name == p.name && p1.age == p.age);

    printf("---------------------\n");
    for(size_t i = 0; i < singly_list_get_length(&list); i++){
        singly_list_get(&list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("singly_list_insert() and singly_list_insert_at() test passed\n\n");

    singly_list_set(&list, 0, &p4);
    singly_list_get(&list, 0, &p);
    assert(p4.name == p.name && p4.age == p.age);

    printf("---------------------\n");
    for(size_t i = 0; i < singly_list_get_length(&list); i++){
        singly_list_get(&list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("singly_list_set() and singly_list_get() test passed\n\n");

    singly_list_remove(&list, 0, &p);
    assert(singly_list_get_length(&list) == 2);
    assert(p4.name == p.name && p4.age == p.age);
    singly_list_remove_at(&list, list.head, &p);
    assert(singly_list_get_length(&list) == 1);
    assert(p1.name == p.name && p1.age == p.age);

    printf("---------------------\n");
    for(size_t i = 0; i < singly_list_get_length(&list); i++){
        singly_list_get(&list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("singly_list_remove() and singly_list_remove_at() test passed\n\n");

    assert(singly_list_destroy(&list) == true);
}

int main() {
    test1();
    printf("--------------------------------------\n\n");
    test2();
    return 0;
}