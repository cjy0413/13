#include <stdio.h>
#include "smm_object.h"
#include "smm_database.h"

#define BOARDFILEPATH   "marbleBoardConfig.txt"
#define LISTNO_NODE     0

int main(void) {
    FILE *fp;
    char name[100];
    int type, credit, energy;
    int i;

    fp = fopen(BOARDFILEPATH, "r");
    if (fp == NULL) {
        printf("[ERROR] failed to open %s.\n", BOARDFILEPATH);
        return -1;
    }

    printf("Reading board component......\n");
    while (fscanf(fp, "%s %d %d %d", name, &type, &credit, &energy) == 4) {
        // 1. 동적 할당으로 보드칸 객체 생성 후 void*로 받기
        void* obj = smmObj_genObject(name, SMMOBJ_TYPE_BOARD, type, credit, energy, 0);
        // 2. 연결 리스트(0번 리스트)에 추가
        smmdb_addTail(LISTNO_NODE, obj);
    }
    fclose(fp);

    printf("Total number of board nodes: %d\n\n", smmdb_len(LISTNO_NODE));

    // 3. 연결 리스트에서 하나씩 꺼내어 출력 검증
    for (i = 0; i < smmdb_len(LISTNO_NODE); i++) {
        void* obj = smmdb_getData(LISTNO_NODE, i);
        printf("node %2d: %s (%s) - credit:%d, energy:%d\n",
               i,
               smmObj_getObjectName(obj),
               smmObj_getTypeName(smmObj_getObjectType(obj)),
               smmObj_getObjectCredit(obj),
               smmObj_getObjectEnergy(obj));
    }

    return 0;
}