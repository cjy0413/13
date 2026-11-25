#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "smm_object.h"

#define MAX_CHARNAME    100
#define MAX_NODETYPE    7
#define MAX_GRADE       9

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture", "restaurant", "laboratory", "home",
    "gotoLab", "foodChance", "festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME] = {
    "A+", "A0", "A-", "B+", "B0", "B-", "C+", "C0", "C-"
};

// 보드칸과 성적을 모두 담을 수 있도록 확장된 구조체
typedef struct {
    char name[MAX_CHARNAME];
    int objType;
    int type;
    int credit;
    int energy;
    int grade;
} smmObj_object_t;

// malloc으로 구조체 메모리를 동적 할당하고 void*로 반환
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade) {
    smmObj_object_t* ptr = (smmObj_object_t*)malloc(sizeof(smmObj_object_t));
    if (ptr == NULL) return NULL;

    strcpy(ptr->name, name);
    ptr->objType = objType;
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return (void*)ptr;
}

// void* 포인터를 구조체 포인터로 형변환하여 멤버 값 반환
char* smmObj_getObjectName(void* obj) {
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->name;
}

int smmObj_getObjectType(void* obj) {
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->type;
}

int smmObj_getObjectCredit(void* obj) {
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->credit;
}

int smmObj_getObjectEnergy(void* obj) {
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->energy;
}

int smmObj_getObjectGrade(void* obj) {
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->grade;
}

char* smmObj_getTypeName(int type) {
    return smmNodeName[type];
}

char* smmObj_getGradeName(int grade) {
    return smmGradeName[grade];
}