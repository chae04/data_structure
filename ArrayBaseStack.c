#include <stdio.h>
#include <stdlib.h>
#include "ArrayBaseStack.h"

void StackInit(Stack* pstack) {
    pstack->topIndex = -1;          // topIndex의 -1은 빈 상태를 의미함
}

int SIsEmpty(Stack* pstack) {
    if(pstack->topIndex == -1)      // 스택이 비어있다면
        return TRUE;
    else
        return FALSE;
}

void SPush(Stack* pstack, Data data) {
    pstack->topIndex++;     // 데이터 추가를 위한 인덱스 값 증가
    pstack->stackArr[pstack->topIndex] = data;  // 데이터 저장
}

Data SPop(Stack* pstack) {
    if(SIsEmpty(pstack)) {
        printf("Stack Memory Error!\n");
        exit(-1);
    }

    Data data = pstack->stackArr[pstack->topIndex];
    pstack->topIndex--;     // pop 연산의 결과로 topIndex 값 하나 감소
    return data;            // 삭제되는 데이터 반환
}

Data SPeek(Stack* pstack) {
    if(SIsEmpty(pstack)) {
        printf("Stack Memory Error!\n");
        exit(-1);
    }
    return pstack->stackArr[pstack->topIndex];      // 맨 위에 저장된 데이터 반환
}