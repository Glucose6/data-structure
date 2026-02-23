#include <stdio.h>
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

    singly_list_insert(list, 0, &p1);
    singly_list_insert(list, singly_list_get_length(list), &p2);
    singly_list_insert(list, singly_list_get_length(list), &p3);

    assert(singly_list_get_length(list) == 3);
    singly_list_get(list, 0, &p);
    assert(p1.name == p.name && p1.age == p.age);
    singly_list_get(list, 1, &p);
    assert(p2.name == p.name && p2.age == p.age);
    singly_list_get(list, 2, &p);
    assert(p3.name == p.name && p3.age == p.age);

    // insert p4 after the list->head
    singly_list_insert_at(list, list->head, &p4);
    assert(singly_list_get_length(list) == 4);
    singly_list_get(list, 1, &p);
    assert(p4.name == p.name && p4.age == p.age);

    for(size_t i = 0; i < singly_list_get_length(list); ++i){
        singly_list_get(list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }

    printf("length: %d\n", singly_list_get_length(list));

    singly_list_set(list, 0, &p4);
    assert(singly_list_get_length(list) == 4);
    singly_list_get(list, 0, &p);
    assert(p4.name == p.name && p4.age == p.age);

    // remove the second element and the element is p4
    singly_list_remove(list, 1, &p);
    assert(singly_list_get_length(list) == 3);
    assert(p4.name == p.name && p4.age == p.age);

    // remove the second element and the element is p2
    assert(singly_list_get_length(list) == 2);
    
    // assert(p2.name == p.name && p2.age == p.age);

    printf("---------------------\n");

    for(size_t i = 0; i < singly_list_get_length(list); i++){
        singly_list_get(list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }

    singly_list_get(list, 0, &p);
    printf("name: %s, age: %d\n", p.name, p.age);

    singly_list_destroy(list);
}

void test2(){
    SinglyList list;
    singly_list_init(&list, sizeof(Person));
    Person p1 = {"zhangsan", 18};
    Person p2 = {"lisi", 19};
    Person p3 = {"wangwu", 20};

    singly_list_insert(&list, 0, &p1);
    singly_list_insert(&list, 0, &p2);
    singly_list_insert_at(&list, list.head, &p3);

    Person p;
    for(size_t i = 0; i < singly_list_get_length(&list); i++){
        singly_list_get(&list, i, &p);
        printf("name: %s, age: %d\n", p.name, p.age);
    }

    singly_list_destroy(&list);
}

int main() {
    test1();
    printf("-----------------------\n");
    test2();
    return 0;
}