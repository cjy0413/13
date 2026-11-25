#include <stdio.h>
#include <stdlib.h> // malloc, free 함수를 사용하기 위해 필요합니다.
#include <string.h> // strcpy 함수를 사용하기 위해 필요합니다.

// 1. 책 정보를 담는 Book 구조체 정의[cite: 78]
struct Book {
    int number;
    char title[30];
};

int main(void) {
    struct Book *p;

    // 2. Book 구조체 2개 크기만큼 메모리를 동적으로 빌려옵니다[cite: 78].
    p = (struct Book *)malloc(2 * sizeof(struct Book));
    if (p == NULL) {
        printf("메모리 할당 오류\n");
        return -1;
    }

    // 3. 첫 번째 구조체(p)에 데이터 저장[cite: 78]
    p->number = 1;
    strcpy(p->title, "C Programming");

    // 4. 두 번째 구조체(p + 1)에 데이터 저장[cite: 78]
    (p + 1)->number = 2;
    strcpy((p + 1)->title, "Electronics");

    // 잘 저장되었는지 화면에 출력해서 확인합니다.
    printf("Book 1: %d, %s\n", p->number, p->title);
    printf("Book 2: %d, %s\n", (p + 1)->number, (p + 1)->title);

    // 5. 다 쓴 동적 메모리를 반납합니다[cite: 78].
    free(p);

    return 0;
}