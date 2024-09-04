#include <stdio.h>
#include <stdlib.h>
#include "ListBaseQueue.h"

void QueueInit(Queue* pq) {
    pq->front = NULL;
    pq->rear = NULL;
}

int QIsEmpty(Queue* pq) {
    if(pq->front == NULL) {         // F에 NULL이 저장되어 있으면,
        return TRUE;                // 큐가 텅 빈 것이므로 TRUE를 반환한다.
    }
    else {
        return FALSE;
    }
}

void Enqueue(Queue* pq, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->next = NULL;
    newNode->data = data;

    if(QIsEmpty(pq)) {                  // 첫 번째 노드의 추가라면,
        pq->front = newNode;            // front가 새 노드를 가리키게 하고.
        pq->rear = newNode;             // rear도 새 노드를 가리키게 한다.
    }
    else {                              // 두 번째 이후의 노드 추가라면,
        pq->rear->next = newNode;       // 마지막 노드가 새 노드를 가리키게 하고,
        pq->rear = newNode;             // rear가 새 노드를 가리키게 한다.
    }
}

Data Dequeue(Queue* pq) {
    if(QIsEmpty(pq)) {
        printf("Queue Memory Error!");
        exit(-1);
    }

    Node* delNode = pq->front;          // 삭제할 노드의 주소 값 저장
    Data delData = delNode->data;       // 삭제할 노드가 지닌 값 저장
    pq->front = pq->front->next;        // 삭제할 노드의 다음 노드를 front가 가리킴

    free(delNode);
    return delData;
}

Data QPeek(Queue* pq) {
    if(QIsEmpty(pq)) {
        printf("Queue Memory Error!");
        exit(-1);
    }

    return pq->front->data;
}