#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"

#define BOARDFILEPATH       "marbleBoardConfig.txt"
#define MAX_CHARNAME        100
#define GRADUATE_CREDIT     30

#define LISTNO_NODE         0  // 0번 리스트: 보드칸 목록
#define LISTNO_OFFSET_GRADE 1  // 1번 리스트부터: 각 플레이어의 성적 목록

// 플레이어 구조체 정의
typedef struct {
    char name[MAX_CHARNAME];
    int position;
    int energy;
    int accumCredit;
    int flag_graduate;
} player_t;

// 배열 대신 포인터로 선언하여 실행 중 동적 할당[cite: 84]
static player_t *cur_player = NULL;

// 플레이어 수만큼 동적 메모리 할당 및 초기화[cite: 84]
void generatePlayers(int n, int initEnergy) {
    int i;
    cur_player = (player_t*)malloc(n * sizeof(player_t));
    if (cur_player == NULL) {
        printf("[ERROR] 플레이어 메모리 할당 실패\n");
        exit(1);
    }

    for (i = 0; i < n; i++) {
        printf("플레이어 %d의 이름을 입력하세요: ", i);
        scanf("%s", cur_player[i].name);
        while (getchar() != '\n');

        cur_player[i].position = 0;
        cur_player[i].energy = initEnergy;
        cur_player[i].accumCredit = 0;
        cur_player[i].flag_graduate = 0;
    }
}

// 성적 이력 검색 함수: 이미 수강한 강의인지 확인
void* findGrade(int player, char *lectureName) {
    int list_nr = LISTNO_OFFSET_GRADE + player;
    int size = smmdb_len(list_nr);
    int i;

    for (i = 0; i < size; i++) {
        void* gradeObj = smmdb_getData(list_nr, i);
        if (strcmp(smmObj_getObjectName(gradeObj), lectureName) == 0) {
            return gradeObj; // 이미 수강한 기록이 있으면 해당 객체 반환
        }
    }
    return NULL; // 수강한 적이 없으면 NULL 반환
}

// 성적 출력 함수: 플레이어의 연결 리스트에서 성적을 하나씩 꺼내 출력
void printGrades(int player) {
    int list_nr = LISTNO_OFFSET_GRADE + player;
    int size = smmdb_len(list_nr);
    int i;

    printf("\n  === [%s님의 성적표 (총 %d과목)] ===\n", cur_player[player].name, size);
    if (size == 0) {
        printf("  수강 완료한 강의가 없습니다.\n");
    } else {
        for (i = 0; i < size; i++) {
            void* gradeObj = smmdb_getData(list_nr, i);
            printf("  %d. %-14s | %2d학점 | 성적: %s\n",
                   i + 1,
                   smmObj_getObjectName(gradeObj),
                   smmObj_getObjectCredit(gradeObj),
                   smmObj_getGradeName(smmObj_getObjectGrade(gradeObj)));
        }
    }
    printf("  ====================================\n\n");
}

// 주사위 굴리기 전 입력 처리 ('g' 입력 시 성적 출력, Enter 입력 시 주사위 굴림)[cite: 89]
int rolldie(int player) {
    char c;
    while (1) {
        printf("  -> 주사위를 굴리려면 Enter를 누르세요 (성적 확인은 'g' 입력): ");
        c = getchar();
        if (c == '\n') {
            break;
        }
        while (getchar() != '\n'); // 남은 입력 버퍼 비우기

        if (c == 'g' || c == 'G') {
            printGrades(player);
        } else {
            break;
        }
    }
    return (rand() % 6) + 1;
}

// 플레이어 이동 함수
void goForward(int player, int step, int board_nr) {
    int i;
    void* homeObj = smmdb_getData(LISTNO_NODE, 0);
    int homeEnergy = smmObj_getObjectEnergy(homeObj);

    for (i = 0; i < step; i++) {
        cur_player[player].position = (cur_player[player].position + 1) % board_nr;
        if (cur_player[player].position == 0) {
            cur_player[player].energy += homeEnergy;
            printf("  -> [우리집 경유] 에너지 +%d 보충! (현재 에너지: %d)\n",
                   homeEnergy, cur_player[player].energy);
        }
    }

    void* curNodeObj = smmdb_getData(LISTNO_NODE, cur_player[player].position);
    printf("  -> %s님이 %d칸 이동하여 [%s] 칸에 도착했습니다.\n",
           cur_player[player].name, step, smmObj_getObjectName(curNodeObj));
}

// 도착한 보드칸 동작 수행 및 성적 생성/저장[cite: 89]
void actionNode(int player) {
    int pos = cur_player[player].position;
    void* boardObj = smmdb_getData(LISTNO_NODE, pos);

    char* nodeName = smmObj_getObjectName(boardObj);
    int type = smmObj_getObjectType(boardObj);
    int credit = smmObj_getObjectCredit(boardObj);
    int energy = smmObj_getObjectEnergy(boardObj);

    switch (type) {
        case SMMNODE_TYPE_LECTURE:
            // 중복 수강 여부 확인[cite: 89]
            if (findGrade(player, nodeName) != NULL) {
                printf("  -> [중복 수강] %s 강의는 이미 수강했습니다.\n", nodeName);
            } else if (cur_player[player].energy >= energy) {
                int grade = rand() % 9; // 0(A+) ~ 8(C-) 랜덤 성적 부여
                cur_player[player].energy -= energy;
                cur_player[player].accumCredit += credit;

                // 성적 객체 동적 생성 후 플레이어 성적 리스트에 추가[cite: 89]
                void* gradeObj = smmObj_genObject(nodeName, SMMOBJ_TYPE_GRADE, type, credit, energy, grade);
                smmdb_addTail(LISTNO_OFFSET_GRADE + player, gradeObj);

                printf("  -> [강의 수강] %s 수강 완료! (학점 +%d, 에너지 -%d, 성적: %s)\n",
                       nodeName, credit, energy, smmObj_getGradeName(grade));
            } else {
                printf("  -> [에너지 부족] 에너지가 부족하여 %s 강의를 들을 수 없습니다.\n", nodeName);
            }
            break;

        case SMMNODE_TYPE_RESTAURANT:
            cur_player[player].energy += energy;
            printf("  -> [식당 방문] %s에서 식사! (에너지 +%d)\n", nodeName, energy);
            break;

        case SMMNODE_TYPE_HOME:
            printf("  -> [우리집 도착] 편안히 휴식을 취합니다.\n");
            break;

        default:
            printf("  -> [%s] 칸에 머무릅니다. (%s)\n", nodeName, smmObj_getTypeName(type));
            break;
    }
}

int main(void) {
    FILE *fp;
    char name[100];
    int type, credit, energy;
    int board_nr = 0;
    int player_num = 0;
    int turn = 0;

    srand((unsigned int)time(NULL));

    // 1. 보드 설정 파일 읽기 및 연결 리스트 저장
    fp = fopen(BOARDFILEPATH, "r");
    if (fp == NULL) {
        printf("[ERROR] failed to open %s.\n", BOARDFILEPATH);
        return -1;
    }

    while (fscanf(fp, "%s %d %d %d", name, &type, &credit, &energy) == 4) {
        void* obj = smmObj_genObject(name, SMMOBJ_TYPE_BOARD, type, credit, energy, 0);
        smmdb_addTail(LISTNO_NODE, obj);
        board_nr++;
    }
    fclose(fp);

    // 2. 플레이어 수 입력 및 동적 할당[cite: 84]
    while (player_num < 2 || player_num > 4) {
        printf("플레이어 수를 입력하세요 (2~4명): ");
        scanf("%d", &player_num);
        while (getchar() != '\n');
    }

    void* homeObj = smmdb_getData(LISTNO_NODE, 0);
    generatePlayers(player_num, smmObj_getObjectEnergy(homeObj));

    // 3. 게임 턴 진행
    while (1) {
        int die;
        int pos = cur_player[turn].position;
        void* curNodeObj = smmdb_getData(LISTNO_NODE, pos);

        printf("\n--- [%s의 턴] (위치: %s | 학점: %d/%d | 에너지: %d) ---\n",
               cur_player[turn].name,
               smmObj_getObjectName(curNodeObj),
               cur_player[turn].accumCredit,
               GRADUATE_CREDIT,
               cur_player[turn].energy);

        die = rolldie(turn);
        printf("  -> 주사위 결과: %d\n", die);

        goForward(turn, die, board_nr);
        actionNode(turn);

        // 졸업 조건 달성 시 승자 성적 출력 후 종료[cite: 89]
        if (cur_player[turn].accumCredit >= GRADUATE_CREDIT) {
            cur_player[turn].flag_graduate = 1;
            printf("\n축하합니다! %s님이 총 %d학점을 달성하여 졸업했습니다!\n",
                   cur_player[turn].name, cur_player[turn].accumCredit);
            printGrades(turn);
            break;
        }

        turn = (turn + 1) % player_num;
    }

    // 동적 할당된 플레이어 메모리 반납
    free(cur_player);

    return 0;
}