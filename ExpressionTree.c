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

// int EvaluateExpTree(BTreeNode* pt) {

// }

void ShowNodeData(int data) {
    if(0 <= data && data <= 9)      // 피연산자 출력
        printf("%d ", data);
    else                            // 연산자 출력
        printf("%c ", data);
}

void ShowPrefixTypeExp(BTreeNode* bt) {     // 전위 표기법으로 수식 출력
    PreorderTraverse(bt);
}

void ShowInfixTypeExp(BTreeNode* bt) {      // 중위 표기법으로 수식 출력
    InorderTraverse(bt);
}

void ShowPostfixTypeExp(BTreeNode* bt) {    // 후위 표기법으로 수식 출력
    PostorderTraverse(bt);
}
