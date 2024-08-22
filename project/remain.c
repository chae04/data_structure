#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100  // 숫자 최대 크기

typedef struct Node {
    char data[MAX];
    struct Node* next;
}Node;

typedef struct TreeNode {
    char data[MAX];
    struct TreeNode* right;
    struct TreeNode* left;
    struct TreeNode* next;
}TreeNode;

typedef struct Stack {
    Node* top;
    int size;
}Stack;

typedef struct Queue {
    Node* front;
    Node* rear;
    int size;
}Queue;

typedef struct Tree {
    TreeNode* root;
}Tree;

typedef struct TreeStack {
    TreeNode* top;
    int size;
}TreeStack;

void TreeStackPush(TreeStack* treeStack, TreeNode* node) {
    node->next = treeStack->top;
    treeStack->top = node;
    treeStack->size++;
}

TreeNode* TreeStackPop(TreeStack* treeStack) {
    TreeNode* curNode = treeStack->top;
    treeStack->top = curNode->next;
    treeStack->size--;
    curNode->next = NULL;   // Pop된 노드의 왼쪽 포인터를 초기화 (중요)
    return curNode;
}

void stackPush(Stack* stack, char data[MAX]) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

void queuePush(Queue* queue, char data[MAX]) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = NULL;
    queue->size++;

    if (queue->front == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    }
    else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
}

char* stackPop(Stack* stack) {
    if (stack->size == 0) return NULL;
    stack->size--;
    Node* newNode = stack->top;
    char* data = (char*)malloc(sizeof(char) * MAX);
    strcpy(data, newNode->data);
    stack->top = newNode->next;
    free(newNode);
    return data;
}

char* queuePop(Queue* queue) {
    if (queue->size == 0) return NULL;
    queue->size--;
    Node* newNode = queue->front;
    char* data = (char*)malloc(sizeof(char) * MAX);
    strcpy(data, newNode->data);
    queue->front = newNode->next;
    free(newNode);
    return data;
}

int operatorPriority(char op) {
    if (op == '+' || op == '-') 
        return 1;
    if (op == '*' || op == '/' || op == '%')
        return 2;
    if (op == '^')
        return 3;
    if (op == '(')
        return 0;
    return -1;
}

int CompareOperatorPriorities(char op1, char op2) {
    if (operatorPriority(op1) < operatorPriority(op2))  // 1보다 2가 우선순위가 높으면 return 1 (그대로 push)
        return 1;
    else
        return 0;
}

// 트리 후위순회
void postfix(TreeNode* node) {
    if (node == NULL) {
        return;
    }
    postfix(node->left);
    postfix(node->right);
    printf("%s ", node->data);
}

int calculator(TreeNode* cur) {
    int result;
    int i;
    if (cur->data[0] == '\0') return 0;

    if (cur->left == NULL && cur->right == NULL) {
        int number = 0;
        for (i=0;cur->data[i] != '\0'; i++){
            number = number * 10 + (int)(cur->data[i] - '0');
        }
        return number;
    }

    int a = calculator(cur->left);
    int b = calculator(cur->right);

    switch (cur->data[0]) {
        case '+':
            return a+b;
        case '-':
            return a-b;
        case '*':
            return a*b;
        case '/':
            if (b == 0) {
                printf("Module by zero\n");
                return 0;
            }
            return a/b;
        case '%':
            if (b == 0) {
                printf("Module by zero\n");
                return 0;
            }
            return a%b;
        case '^':
            result = 1;
            for (i=0;i<b;i++){
                result *= a;
            }
            return result;
    }
    return 0;
}

TreeNode* makeTreeNode(char* data) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    strcpy(node->data, data);
    node->left = NULL;
    node->right = NULL;
    node->next = NULL;
    return node;
}

int main() {
    printf(">> ");
    char x;
    char num[MAX];  // 숫자 저장할 배열
    char op[2]; // 연산자 저장할 배열
    int numIdx = 0;

    // 후위표기법 저장할 큐
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    

    // 계산 과정에서 필요한 스택
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    stack->size = 0;

    // 수식 입력받기(postorder로 변환)
    while ((x = getchar()) != '\n') {
        if (x == ' ') continue;
        else if (x >= '0' && x <= '9') {
            num[numIdx] = x;
            numIdx++;
            num[numIdx] = '\0'; // 숫자의 끝 지정
        }
        else if (x == '+' || x == '-' || x == '*' || x == '/' || x == '%' || x == '^') {
            // 연산자를 만나면 숫자를 큐에 넣기
            if (num[0] != '\0') {
                queuePush(queue, num);
                numIdx = 0;
                num[0] = '\0';
            }


            // 연산자 배열로 초기화
            op[0] = x;
            op[1] = '\0';
            while (stack->size > 0 && CompareOperatorPriorities(stack->top->data[0], op[0]) != 1) {
                queuePush(queue, stackPop(stack));
            }
            stackPush(stack, op);
        }
        else if (x == '(') {
            op[0] = x;
            op[1] = '\0';
            stackPush(stack, op);

        }
        else if (x == ')') {
            if (num[0] != '\0') {
                queuePush(queue, num);
                num[0] = '\0';
                numIdx = 0;
            }
            while (stack->size > 0 && stack->top->data[0] != '(') {
                queuePush(queue, stackPop(stack));
            }
            if (stack->size > 0 && stack->top->data[0] == '(') {
                stackPop(stack);    // '(' 제거
            }
        }
        else {
            printf("Input Error(입력 형식 오류)\n");
        }
    }
    
    // 마지막 남은 숫자 입력
    if (num[0] != '\0') {
        queuePush(queue, num);
        num[0] = '\0';
        numIdx = 0;
    }

    // 마지막 남은 연산자 입력
    while (stack->size > 0) {
        queuePush(queue, stackPop(stack));
    }
    
    // 계산과정에 쓸 스택 초기화
    stack->top = NULL;
    stack->size = 0;

    Tree* tree = (Tree*)malloc(sizeof(Tree));
    tree->root = NULL;

    // 트리 노드를 담을 스택 생성 및 초기화
    TreeStack* treeStack = (TreeStack*)malloc(sizeof(TreeStack));
    treeStack->size = 0;
    treeStack->top = NULL;

    // 트리 만들기
    while (queue->size > 0) {
        if (queue->front->data[0] >= '0' && queue->front->data[0] <= '9') {   // 숫자는 일단 stack에 push
            char* number = queuePop(queue);
            if (number == NULL) {
                printf("Input Error_1\n");
                break;
            }
            TreeNode* newNode = makeTreeNode(number);
            TreeStackPush(treeStack, newNode);
            free(number);
        }
        else {  // 연산자 만나면 stack에서 숫자 두개 꺼내서 노드 생성
            if (treeStack->size < 2) {
                printf("Input Error_2\n");
                break;
            }
            TreeNode* rightNode = TreeStackPop(treeStack);
            TreeNode* leftNode = TreeStackPop(treeStack);
            char* operator = queuePop(queue);

            if (rightNode == NULL || leftNode == NULL || operator == NULL) {
                printf("Input Error_3\n");
                break;
            }
            TreeNode* newNode = makeTreeNode(operator);

            newNode->right = rightNode;
            newNode->left = leftNode;
            tree->root = newNode;

            TreeStackPush(treeStack, tree->root);
            free(operator);
        }
    }

    if (treeStack->size == 1) {
        tree->root = TreeStackPop(treeStack);
    }

    // 트리 후위 표기법 확인
    // printf("postorder = ");
    // postfix(tree->root);
    // printf("\n");
    
    int result = calculator(tree->root);
    printf("%d\n", result);
    
    free(queue);
    free(stack);
    free(tree);
    free(treeStack);
    return 0;
} // main

