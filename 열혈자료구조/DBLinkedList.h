#ifndef __DB_LINKED_LISK_H__
#define __DB_LINKED_LISK_H__

#define TRUE 1
#define FALSE 0

typedef int Data;

typedef struct _node {
    Data data;
    struct _node* next;
    struct _node* prev;
}Node;

typedef struct _DLinkedList {
    Node* head;
    Node* tail;
    Node* cur;
    int numOfData;
}DBLinkedList;

typedef DBLinkedList List;

void ListInit(List* plist);
void LInsert(List* plist, Data data);       // 꼬리에 노드를 추가한다.

int LFirst(List* plist, Data* pdata);
int LNext(List* plist, Data* pdata);
int LPrevious(List* plist, Data* pdata);

Data LRemove(List* plist);          // 앞서 참조가 이루어진 노드를 삭제한다.
int LCount(List* plist);

#endif