#include <stdio.h>
#include <stdlib.h> // malloc, free 함수를 사용하기 위해 필요합니다.
#include <string.h> // strcpy 함수를 사용하기 위해 필요합니다.

struct Book {
    int number;
    char title[30];
};

int main(void) {
    int i;
    struct Book **bookshelf;

    // 1. 3개의 Book 구조체 포인터 변수(책장 3줄) 동적 할당[cite: 79]
    bookshelf = (struct Book **)malloc(3 * sizeof(struct Book *));
    if (bookshelf == NULL) {
        printf("메모리 할당 오류\n");
        return -1;
    }

    // 2. 각 줄마다 10개의 Book 구조체 변수(책 10권) 동적 할당[cite: 79]
    for (i = 0; i < 3; i++) {
        bookshelf[i] = (struct Book *)malloc(10 * sizeof(struct Book));
        if (bookshelf[i] == NULL) {
            printf("메모리 할당 오류\n");
            return -1;
        }
    }

    // 3. 배열 기호([][])와 포인터 기호(+, ->)를 섞어서 데이터 저장[cite: 80]
    bookshelf[1][3].number = 5;
    strcpy(bookshelf[1][3].title, "C++ Programming");

    (bookshelf[2] + 4)->number = 3;
    strcpy((bookshelf[2] + 4)->title, "Communications Theory");

    // 4. 저장된 책 정보 출력[cite: 80]
    printf("book (1,3) : %i, %s\n", (bookshelf[1] + 3)->number, (bookshelf[1] + 3)->title);
    printf("book (2,4) : %i, %s\n", bookshelf[2][4].number, bookshelf[2][4].title);

    // 5. 2차원 구조체 메모리 반납 (빌린 순서의 반대로 안쪽부터 먼저 반납!)[cite: 79, 80]
    for (i = 0; i < 3; i++) {
        free(bookshelf[i]);
    }
    free(bookshelf);

    return 0;
}