#ifndef SMM_OBJECT_H
#define SMM_OBJECT_H

// 객체 종류 (보드칸 vs 성적)
#define SMMOBJ_TYPE_BOARD         0
#define SMMOBJ_TYPE_GRADE         1

// 보드칸 유형
#define SMMNODE_TYPE_LECTURE      0
#define SMMNODE_TYPE_RESTAURANT   1
#define SMMNODE_TYPE_LABORATORY   2
#define SMMNODE_TYPE_HOME         3
#define SMMNODE_TYPE_GOTOLAB      4
#define SMMNODE_TYPE_FOODCHANCE   5
#define SMMNODE_TYPE_FESTIVAL     6

// 동적 객체 생성 및 조회 함수
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade);
char* smmObj_getObjectName(void* obj);
int smmObj_getObjectType(void* obj);
int smmObj_getObjectCredit(void* obj);
int smmObj_getObjectEnergy(void* obj);
int smmObj_getObjectGrade(void* obj);
char* smmObj_getTypeName(int type);
char* smmObj_getGradeName(int grade);

#endif