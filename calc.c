#include "bst.h"
#include "calc.h"

int calculate(Node* tree, Node* check)
{
    int result;
    if (tree->data == '\0') return 0;

    if (tree->left == NULL && tree->right == NULL)
    {
        return tree->data - '0';    //data가 문자열이라서
    }
    int a = calculate(tree->left, check);
    int b = calculate(tree->right, check);

    switch (tree->data)
    {
    case '+':
        return a + b;

    case '-':
        return a - b;

    case '*':
        return a * b;

    case '/':
        if (b == 0) {
            printf("Modulo by zero\n");
            check->data = 0;
            return 0;
        }
        return a / b;

    case '%':
        if (b == 0) {
            printf("Modulo by zero\n");
            check->data = 0;
            return 0;
        }
        return a % b;

    case '^':
        result = 1;
        for (int i = 0; i < b; i++)
        {
            result *= a;
        }
        return result;
    }
}