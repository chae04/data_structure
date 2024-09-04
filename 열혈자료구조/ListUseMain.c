#include <stdio.h>
#include "ArrayList.h"

int main() {
    // ArrayList의 생성 및 초기화
    List list;
    ListInit(&list);
    int i, sum = 0;
    int data;

    // 정수 1부터 9까지 저장
    for(i=1; i<10; i++) {
        LInsert(&list, i);
    }
    
    // 합의 계산 및 출력
    if(LFirst(&list, &data)) {
        sum += data;
        while(LNext(&list, &data)) {
            sum += data;
        }
    }
    printf("SUM = %d\n", sum);

    // 2의 배수 3의 배수 삭제
    if(LFirst(&list, &data)) {
        if(data % 2 == 0 || data % 3 == 0) {
            LRemove(&list);
        }
        while(LNext(&list, &data)) {
            if(data % 2 == 0 || data % 3 == 0) {
                LRemove(&list);
            }
        }
    }

    // 삭제 후 저장된 데이터 전체 출력
    if(LFirst(&list, &data)) {
        printf("list = %d ", data);
        while(LNext(&list, &data)) {
            printf("%d ", data);
        }
    }
}