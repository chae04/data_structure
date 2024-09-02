#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "ExpressionTree.h"
#include "ListBaseStack.h"

BTreeNode* MakeExpTree(char exp[]) {
    Stack stack;
    BTreeNode* pnode;

    int expLen = strlen(exp);
    int i;
    
    StackInit(&stack);

    for(i=0; i<expLen; i++) {
        pnode = MakeBTreeNode();

        if(isdigit(exp[i])) {       // 피연산자라면,
            SetData(pnode, exp[i] - '0');       // 문자를 정수로 바꿔서 저장
        }
        else {          // 연산자라면,
            MakeRightSubTree(pnode, SPop(&stack));
            MakeLeftSubTree(pnode, SPop(&stack));
            SetData(pnode, exp[i]);
        }
        SPush(&stack, pnode);
    }
    return SPop(&stack);
}

int EvaluateExpTree(BTreeNode* bt) {
    int op1, op2;

    if(GetLeftSubTree(bt) == NULL & GetRightSubTree(bt) == NULL)        // 단말 노드라면
        return GetData(bt);
        
    op1 = EvaluateExpTree(GetLeftSubTree(bt));      // 첫 번째 피연산자
    op2 = EvaluateExpTree(GetRightSubTree(bt));     // 두 번재 피연산자

    switch(GetData(bt)) {       // 연산자를 확인하여 연산 진행
        case '+':
            return op1+op2;
        case '-':
            return op1-op2;
        case '*':
            return op1*op2;
        case '/':
            return op1/op2;
    }
    return 0;
}

void ShowNodeData(int data) {
    if(0 <= data && data <= 9)      // 피연산자 출력
        printf("%d ", data);
    else                            // 연산자 출력
        printf("%c ", data);
}

void ShowPrefixTypeExp(BTreeNode* bt) {     // 전위 표기법으로 수식 출력
    PreorderTraverse(bt, ShowNodeData);
}

void ShowInfixTypeExp(BTreeNode* bt) {      // 중위 표기법으로 수식 출력
    // InorderTraverse(bt, ShowNodeData);   // 출력할 때 괄호는 없이 출력됨

    // 아래는 괄호 포함해서 출력하는 법
    if(bt == NULL)
        return;
    if(bt->left != NULL || bt->right != NULL)
        printf(" ( ");

    ShowInfixTypeExp(bt->left);     // 첫 번째 피연산자 출력
    ShowNodeData(bt->data);         // 연산자 출력
    ShowInfixTypeExp(bt->right);    // 두 번째 피연산자 출력

    if(bt->left != NULL || bt->right != NULL)
        printf(" ) ");
}

void ShowPostfixTypeExp(BTreeNode* bt) {    // 후위 표기법으로 수식 출력
    PostorderTraverse(bt, ShowNodeData);
}
