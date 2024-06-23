#ifndef BST_H
#define BST_H

#include <stdio.h>
#include <stdlib.h>

//queue-----------------------------------------------
typedef struct Qnode
{
    char data;
    struct Qnode* next;
}Qnode;

typedef struct Queue
{
    Qnode* front;
    Qnode* rear;
}Queue;

void qinit(Queue* q);   //queue 초기화
int QisEmpty(Queue* q);
void enqueue(Queue* q, char data); 
char dequeue(Queue* q);



//tree-----------------------------------------------
typedef struct Node {
    char data;
    struct Node* left;  //tree와 queue에서는 left를 next로 사용
    struct Node* right;
}Node;

Node* makeNode();
void putData(Node* n, char data);   //데이터 삽입
void leftSub(Node* main, Node* sub);    //왼쪽서브트리로 연결
void rightSub(Node* main, Node* sub);   //오른쪽서브트리로 연결
void postorder(Node* tree);     //후위표기법으로 잘 전환됐는지 확인 목적
Node* makeTree(Queue* postfix);




//stack------------------------------------------------
typedef struct Snode
{
    Node* data;
    struct Snode* next;
} Snode;

typedef struct Stack
{
    Snode* top;
}Stack;

void sinit(Stack* stack);    //스택초기화
int isEmpty(Stack* stack);  //비었는지 확인
void push(Stack* stack, Node* data);     //data 삽입
Node* pop(Stack* stack);    //top data 반환 후 삭제
int operatorLevel(char op); //우선순위 지정
int preOp(char op1, char op2);  // 우선순위 비교
char topData(Stack* stack); //데이터 반환
void changeToPostfix(Queue* q, Queue* postfix);

#endif