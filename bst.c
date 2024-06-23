#include "bst.h"

//tree-------------------------------------------
Node* makeNode()
{
    Node* new = (Node*)malloc(sizeof(Node));
    new->left = NULL;
    new->right = NULL;
    new->data = '\0';
    return new;
}

void putData(Node* n, char data)    //데이터 삽입
{
    n->data = data;
}

void leftSub(Node* tree, Node* sub)
{
    if (tree->left != NULL) //서브트리 존재하면 지우고 생성
    {
        free(tree->left);
    }
    tree->left = sub;
}

void rightSub(Node* tree, Node* sub)
{
    if (tree->right != NULL)
    {
        free(tree->right);
    }
    tree->right = sub;
}

void postorder(Node* tree) {    //postfix 확인
    if (tree == NULL) return;
    postorder(tree->left);
    postorder(tree->right);
    printf("%c", tree->data);
}

Node* makeTree(Queue* postfix)
{
    Stack stack;
    sinit(&stack);
    char data;

    while (QisEmpty(postfix) != 1)
    {
        data = dequeue(postfix);

        if (operatorLevel(data) == -1)  //숫자이면
        {
            Node* newNode = makeNode();
            putData(newNode, data);
            push(&stack, newNode);
        }
        else
        {
            Node* newNode = makeNode();
            putData(newNode, data);

            Node* rightsubTree = pop(&stack);
            Node* leftsubTree = pop(&stack);

            rightSub(newNode, rightsubTree);
            leftSub(newNode, leftsubTree);

            push(&stack, newNode);
        }
    }
    return pop(&stack);
}



//stack------------------------------------------------
void sinit(Stack* stack)
{
    stack->top = NULL;
}

int isEmpty(Stack* stack)
{
    if (stack->top == NULL) return 1; //빈 스택
    else return 0;
}

void push(Stack* stack, Node* data)
{
    Snode* newNode = (Snode*)malloc(sizeof(Snode));
    newNode->data = data;   //데이터 저장
    newNode->next = stack->top; //새 노드가 기존 top 가리킴
    stack->top = newNode;   //top이 새 노드 가리킴
}

Node* pop(Stack* stack)
{
    Snode* nd;
    Node* data;

    if (isEmpty(stack) == 1)
    {
        printf("Input error\n");
        exit(-1);
    }

    nd = stack->top;
    data = nd->data;

    stack->top = nd->next;
    free(nd);
    return data;
}

// 연산자 우선순위 지정
int operatorLevel(char op)
{
    switch (op)
    {
    case '^':
        return 3;
    case '*':
    case '/':
    case '%':
        return 2;
    case '+':
    case '-':
        return 1;
    case '(':
    case ')':
        return 0;
    }

    return -1;
}

//2개의 연산자의 우선순위 비교
int preOp(char op1, char op2)
{
    int a = operatorLevel(op1);
    int b = operatorLevel(op2);

    if (a > b) {    //a가 b보다 우선순위가 높을 때
        return 1;
    }
    else if (a < b) {   //a가 b보다 우선순위가 낮을 때
        return -1;
    }
    else            //a와 b의 우선순위가 같을 때
        return 0;
}

char topData(Stack* stack)
{
    if (isEmpty(stack) == 1)
    {
        return '\0';
    }
    return stack->top->data->data;
}

void changeToPostfix(Queue* q, Queue* postfix)
{
    Stack stack;
    sinit(&stack);
    char arr_data;

    while (QisEmpty(q) != 1)
    {
        arr_data = dequeue(q);

        if (arr_data >= '0' && arr_data <= '9')   //숫자이면
            enqueue(postfix, arr_data);
        else
        {
            if (arr_data == '(')
            {
                Node* nd = makeNode();
                putData(nd, arr_data);
                push(&stack, nd);
            }
            else if (arr_data == ')') //닫는 괄호 나오면 여는 괄호 나올때까지 pop
            {
                while (isEmpty(&stack) != 1 && topData(&stack) != '(')
                {
                    enqueue(postfix, pop(&stack)->data);
                }
                pop(&stack);    //여는 괄호 지우기
            }
            else   //우선순위 낮으면 pop하고 push
            {
                while (isEmpty(&stack) != 1 && preOp(topData(&stack), arr_data) >= 0) {
                    enqueue(postfix, pop(&stack)->data);
                }
                Node* nd = makeNode();
                putData(nd, arr_data);
                push(&stack, nd);
            }
        }
    }
    while (isEmpty(&stack) != 1)
    {
        enqueue(postfix, pop(&stack)->data);
    }
}

//queue---------------------------------------------------
void qinit(Queue* q)
{
    q->front = NULL;
    q->rear = NULL;
}

int QisEmpty(Queue* q)
{
    if (q->front == NULL)   //빈 큐
        return 1;
    else
        return 0;
}

void enqueue(Queue* q, char data)
{
    Qnode* newNode = (Qnode*)malloc(sizeof(Qnode));
    newNode->next = NULL;
    newNode->data = data;

    if (QisEmpty(q) == 1)
    {
        q->front = newNode;
        q->rear = newNode;
    }
    else
    {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

char dequeue(Queue* q)
{
    Qnode* del;
    char data;

    if (QisEmpty(q) == 1)
    {
        printf("Input error\n");
        exit(-1);
    }

    del = q->front;
    data = del->data;
    q->front = q->front->next;

    free(del);
    return data;
}