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
            MakeLRightSubTree(pnode, SPop(&stack));
            MakeLeftSubTree(pnode, SPop(&stack));
            SetData(pnode, exp[i]);
        }
        SPush(&stack, pnode);
    }
    return SPop(&stack);
}

int EvaluateExpTree(BTreeNode* pt);             // 수식 트리 계산

void ShowPrefixTypeExp(BTreeNode* bt);          // 전위 표기법 기반 출력
void ShowInfixTypeExp(BTreeNode* bt);           // 중위 표기법 기반 출력
void ShowPostfixTypeExp(BTreeNode* bt);         // 후위 표기법 기반 출력
