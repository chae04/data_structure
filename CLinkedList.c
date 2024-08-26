#include <stdio.h>
#include <stdlib.h>
#include "CLinkedList.h"

void ListInit(List* plsit) {
    plsit->tail = NULL;
    plsit->cur = NULL;
    plsit->before = NULL;
    plsit->numOfData = 0;
}

void LInsert(List* plist, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));        // 새 노드 생성
    newNode->data = data;                               // 새 노드에 데이터 저장

    if(plist->tail == NULL) {                    // 첫 번째 노드라면,
        plist->tail = newNode;                  // tail이 새 노드를 가리키게 한다.
        newNode->next = newNode;                // 새 노드 자신을 가리키게 한다.
    }
    else {                                      // 두 번째 이후의 노드라면,
        newNode->next = plist->tail->next;
        plist->tail->next = newNode;
        plist->tail = newNode;
        
    }
    plist->numOfData++;
}

void LInsertFront(List* plist, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));        // 새 노드 생성
    newNode->data = data;                               // 새 노드에 데이터 저장

    if(plist->tail == NULL) {                    // 첫 번째 노드라면,
        plist->tail = newNode;                  // tail이 새 노드를 가리키게 한다.
        newNode->next = newNode;                // 새 노드 자신을 가리키게 한다.
    }
    else {                                      // 두 번째 이후의 노드라면,
        newNode->next = plist->tail->next;
        plist->tail->next = newNode;
    }
    plist->numOfData++;
}

int LFirst(List* plist, Data* pdata) {
    if(plist->tail == NULL) {           // 저장된 노드가 없다면
        return FALSE;
    }

    plist->before = plist->tail;        // before가 꼬리를 가리키게 한다.
    plist->cur = plist->tail->next;     // cur가 머리를 가리키게 한다.

    *pdata = plist->cur->data;          // cur가 가리키는 노드의 데이터 반환
    return TRUE;
}

int LNext(List* plist, Data* pdata) {
    if(plist->tail == NULL) {           // 저장된 노드가 없다면
        return FALSE;
    }

    plist->before = plist->cur;         // before가 다음 노드를 가리키게 한다.
    plist->cur = plist->cur->next;      // cur가 다음 노드를 기리키게 한다.

    *pdata = plist->cur->data;          // cur가 가리키는 노드의 데이터 반환
    return TRUE;
}

Data LRemove(List* plist) {
    Node* rpos = plist->cur;
    Data rdata = rpos->data;

    if(rpos == plist->tail) {                       // 삭제 대상을 tail이 가리킨다면
        if(plist->tail == plist->tail->next) {      // 그리고 마지막 남은 노드라면
            plist->tail = NULL;
        }
        else {
            plist->tail = plist->before;
        }
    }
    plist->before->next = plist->cur->next;
    plist->cur = plist->before;

    free(rpos);
    plist->numOfData--;
    return rdata;
}

int LCount(List* plist) {
    return plist->numOfData;
}