#include <stdio.h>
#include <stdlib.h>
#include "DBLinkedList.h"

void ListInit(List* plist) {
    plist->head = (Node*)malloc(sizeof(Node));
    plist->tail = (Node*)malloc(sizeof(Node));

    plist->head->next = plist->tail;
    plist->head->prev = NULL;

    plist->tail->next = NULL;
    plist->tail->prev = plist->head;

    plist->numOfData = 0;
}

void LInsert(List* plist, Data data) { 
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;

    newNode->next = plist->tail;
    newNode->prev = plist->tail->prev;

    plist->tail->prev->next = newNode;
    plist->tail->prev = newNode;

    plist->numOfData++;
}

int LFirst(List* plist, Data* pdata) {
    if(plist->head->next == plist->tail) {
        return FALSE;
    }

    plist->cur = plist->head->next;             // cur가 첫 번째 노드를 가리키게 함
    *pdata = plist->cur->data;                  // cur가 가리키는 노드의 데이터 반환
    return TRUE;
}

int LNext(List* plist, Data* pdata) {
    if(plist->cur->next == plist->tail) {
        return FALSE;
    }

    plist->cur = plist->cur->next;      // cur를 오른쪽으로 이동
    *pdata = plist->cur->data;          // cur가 가리키는 노드의 데이터 반환
    return TRUE;
}

int LPrevious(List* plist, Data* pdata) {
    if(plist->cur->prev == NULL) {
        return FALSE;
    }

    plist->cur = plist->cur->prev;      // cur를 왼쪽으로 이동
    *pdata = plist->cur->data;          // cur가 가리키는 노드의 데이터 반환
    return TRUE;
}

Data LRemove(List* plist) {
    Node* rNode = plist->cur;
    Data data = rNode->data;

    rNode->prev->next = rNode->next;
    rNode->next->prev = rNode->prev;

    plist->cur = plist->cur->prev;      // cur의 위치를 재조정
    
    plist->numOfData--;
    free(rNode);
    return data;
}

int LCount(List* plist) {
    return plist->numOfData;
}