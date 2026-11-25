#include <stdio.h>
#include <stdlib.h>
#include "smm_database.h"

#define MAX_LIST    20

// 연결 리스트의 한 칸(노드) 구조체
typedef struct node {
    void* obj;
    struct node* next;
} node_t;

static node_t* list_head[MAX_LIST] = {NULL};
static int list_cnt[MAX_LIST] = {0};

// 리스트 맨 뒤에 새로운 데이터(void*) 연결하기
int smmdb_addTail(int list_nr, void* obj) {
    node_t* newNode = (node_t*)malloc(sizeof(node_t));
    if (newNode == NULL) return -1;

    newNode->obj = obj;
    newNode->next = NULL;

    if (list_head[list_nr] == NULL) {
        list_head[list_nr] = newNode;
    } else {
        node_t* ptr = list_head[list_nr];
        while (ptr->next != NULL) {
            ptr = ptr->next;
        }
        ptr->next = newNode;
    }
    list_cnt[list_nr]++;
    return 0;
}

// 리스트에 저장된 총 데이터 개수 반환
int smmdb_len(int list_nr) {
    return list_cnt[list_nr];
}

// 리스트에서 index번째 데이터(void*) 꺼내오기
void* smmdb_getData(int list_nr, int index) {
    node_t* ptr = list_head[list_nr];
    int i;
    for (i = 0; i < index; i++) {
        if (ptr == NULL) return NULL;
        ptr = ptr->next;
    }
    if (ptr == NULL) return NULL;
    return ptr->obj;
}