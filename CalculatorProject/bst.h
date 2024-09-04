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

void qinit(Queue* q);   //queue �ʱ�ȭ
int QisEmpty(Queue* q);
void enqueue(Queue* q, char data); 
char dequeue(Queue* q);



//tree-----------------------------------------------
typedef struct Node {
    char data;
    struct Node* left;  //tree�� queue������ left�� next�� ���
    struct Node* right;
}Node;

Node* makeNode();
void putData(Node* n, char data);   //������ ����
void leftSub(Node* main, Node* sub);    //���ʼ���Ʈ���� ����
void rightSub(Node* main, Node* sub);   //�����ʼ���Ʈ���� ����
void postorder(Node* tree);     //����ǥ������� �� ��ȯ�ƴ��� Ȯ�� ����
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

void sinit(Stack* stack);    //�����ʱ�ȭ
int isEmpty(Stack* stack);  //������� Ȯ��
void push(Stack* stack, Node* data);     //data ����
Node* pop(Stack* stack);    //top data ��ȯ �� ����
int operatorLevel(char op); //�켱���� ����
int preOp(char op1, char op2);  // �켱���� ��
char topData(Stack* stack); //������ ��ȯ
void changeToPostfix(Queue* q, Queue* postfix);

#endif