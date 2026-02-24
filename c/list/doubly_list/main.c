#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "doubly_list.h"

typedef struct {
    char* name;
    int age;
} Person;

void test1(){
    Person p1 = {"Alice", 20};
    Person p2 = {"Bob", 21};
    Person p3 = {"Charlie", 22};
    Person p4 = {"David", 23};
    Person p;

    DoublyList *list = doubly_list_create(sizeof(Person));
    if(!list) return;
    printf("test1() started\n");
    printf("start testing doubly_list_insert() and doubly_list_insert_at()\n");

    doubly_list_insert(list, 0, &p1);
    doubly_list_insert(list, 1, &p2);
    doubly_list_insert(list, 2, &p3);
    doubly_list_insert_at(list, list->tail->prev, &p4);

    assert(doubly_list_get_length(list) == 4);
    doubly_list_get(list, 0, &p);
    assert(p.age == p1.age && strcmp(p.name, p1.name) == 0);
    doubly_list_get(list, 1, &p);
    assert(p.age == p2.age && strcmp(p.name, p2.name) == 0);
    doubly_list_get(list, 2, &p);
    assert(p.age == p4.age && strcmp(p.name, p4.name) == 0);
    doubly_list_get(list, 3, &p);
    assert(p.age == p3.age && strcmp(p.name, p3.name) == 0);

    printf("---------------------\n");
    for(size_t i = 0; i < doubly_list_get_length(list); ++i){
        doubly_list_get(list, i, &p);
        printf("%s, %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("doubly_list_insert() and doubly_list_insert_at() test passed\n\n");


    printf("start testing doubly_list_remove() and doubly_list_remove_at()\n");
    doubly_list_remove(list, 0, &p);
    assert(doubly_list_get_length(list) == 3);
    assert(p.age == p1.age && strcmp(p.name, p1.name) == 0);
    doubly_list_remove_at(list, list->tail->prev, &p);
    assert(doubly_list_get_length(list) == 2);
    assert(p.age == p3.age && strcmp(p.name, p3.name) == 0);

    printf("---------------------\n");
    for(size_t i = 0; i < doubly_list_get_length(list); ++i){
        doubly_list_get(list, i, &p);
        printf("%s, %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("doubly_list_remove() and doubly_list_remove_at() test passed\n\n");

    printf("start testing doubly_list_set() and doubly_list_get()\n");
    doubly_list_set(list, 0, &p3);
    doubly_list_get(list, 0, &p);
    assert(p.age == p3.age && strcmp(p.name, p3.name) == 0);
    printf("---------------------\n");
    for(size_t i = 0; i < doubly_list_get_length(list); ++i){
        doubly_list_get(list, i, &p);
        printf("%s, %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("doubly_list_set() and doubly_list_get() test passed\n\n");
    
    printf("start testing doubly_list_destroy()\n");
    assert(doubly_list_destroy(list) == true);
    printf("doubly_list_destroy() test passed\n\n");
    printf("all tests passed and test1() end\n");
}

void test2(){
    Person p1 = {"Eve", 24};
    Person p2 = {"Frank", 25};
    Person p3 = {"Grace", 26};
    Person p4 = {"Helen", 27};
    Person p;

    DoublyList list;
    doubly_list_init(&list, sizeof(Person));
    printf("test2() started\n");
    printf("start testing doubly_list_insert() and doubly_list_insert_at()\n");
    doubly_list_insert(&list, 0, &p1);
    doubly_list_insert(&list, 1, &p2);
    doubly_list_insert_at(&list, (&list)->head, &p3);
    doubly_list_insert_at(&list, (&list)->tail, &p4);

    assert(doubly_list_get_length(&list) == 4);
    doubly_list_get(&list, 0, &p);
    assert(p.age == p1.age && strcmp(p.name, p1.name) == 0);
    doubly_list_get(&list, 1, &p);
    assert(p.age == p3.age && strcmp(p.name, p3.name) == 0);
    doubly_list_get(&list, 2, &p);
    assert(p.age == p2.age && strcmp(p.name, p2.name) == 0);
    doubly_list_get(&list, 3, &p);
    assert(p.age == p4.age && strcmp(p.name, p4.name) == 0);
    printf("---------------------\n");
    for(size_t i = 0; i < doubly_list_get_length(&list); ++i){
        doubly_list_get(&list, i, &p);
        printf("%s, %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("doubly_list_insert() and doubly_list_insert_at() test passed\n\n");

    printf("start testing doubly_list_remove() and doubly_list_remove_at()\n");
    doubly_list_remove(&list, 0, &p);
    assert(doubly_list_get_length(&list) == 3);
    assert(p.age == p1.age && strcmp(p.name, p1.name) == 0);
    doubly_list_remove_at(&list, (&list)->tail->prev, &p);
    assert(doubly_list_get_length(&list) == 2);
    assert(p.age == p4.age && strcmp(p.name, p4.name) == 0);
    printf("---------------------\n");
    for(size_t i = 0; i < doubly_list_get_length(&list); ++i){
        doubly_list_get(&list, i, &p);
        printf("%s, %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("doubly_list_remove() and doubly_list_remove_at() test passed\n\n");

    printf("start testing doubly_list_set() and doubly_list_get()\n");
    doubly_list_set(&list, 0, &p1);
    doubly_list_get(&list, 0, &p);
    assert(p.age == p1.age && strcmp(p.name, p1.name) == 0);
    printf("---------------------\n");
    for(size_t i = 0; i < doubly_list_get_length(&list); ++i){
        doubly_list_get(&list, i, &p);
        printf("%s, %d\n", p.name, p.age);
    }
    printf("---------------------\n");
    printf("doubly_list_set() and doubly_list_get() test passed\n\n");

    printf("start testing doubly_list_destroy()\n");
    assert(doubly_list_destroy(&list) == true);
    printf("---------------------\n");
    printf("doubly_list_destroy() test passed\n\n");
    printf("all tests passed and test2() end\n");
}
int main(){
    test1();
    printf("-----------------------------------\n");
    test2();

    return 0;
}