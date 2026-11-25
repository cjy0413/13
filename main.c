#include <stdio.h>
#include <stdlib.h> // malloc, free, exit 함수를 쓰기 위해 꼭 필요합니다[cite: 71, 77].

int main(void) {
    char *pc = NULL;
    int i = 0;

    // 1. char 크기(1바이트) 100개만큼의 메모리를 동적으로 빌려옵니다[cite: 73, 77].
    pc = (char *)malloc(100 * sizeof(char));
    
    // 메모리가 부족해서 빌려오지 못했는지 안전하게 확인합니다[cite: 73, 77].
    if (pc == NULL) {
        printf("메모리 할당 오류\n");
        exit(1);
    }

    // 2. 빌려온 공간에 'a'부터 'z'까지 26개의 알파벳을 순서대로 넣습니다.
    for (i = 0; i < 26; i++) {
        pc[i] = 'a' + i;
    }
    
    // 문자열의 끝을 알리는 NULL 문자(0)를 마지막에 넣어줍니다[cite: 77].
    pc[i] = 0;

    // 3. 완성된 문자열을 출력합니다[cite: 77].
    printf("%s\n", pc);

    // 4. 다 쓴 메모리는 반드시 시스템에 반납합니다[cite: 75, 77].
    free(pc);

    return 0;
}