#define _CRT_SECURE_NO_WARNINGS
#include "bst.h"
#include "calc.h"

int main()
{
    Queue* q = (Queue*)malloc(sizeof(Queue));
    char input;
    int cnt;    //입력값이 enter인지 확인
    int double_operator;   //연산자 연속으로 들어오는지 확인
    int pair_op;    //연산자 개수 확인
    int pair_par;   //괄호 짝 확인
    int error;  //오류발생여부 확인
    int end;    //연산자로 끝나는 경우 오류

    while (1)
    {
        qinit(q);

        cnt = 0;
        double_operator = 0;
        pair_op = 0;    //입력이 끝날 때 1이어야 함.
        pair_par = 0;   //입력이 끝날 때 0이어야 함.
        error = 0;
        end = 0;

        printf(">> ");
        while ((input = getchar()) != '\n') //한글자씩 받아옴
        {
            cnt++;
            //연산자 확인
            if (input == '+' || input == '-' || input == '*' || input == '/' || input == '%' || input == '^')
            {
                double_operator++;
                if (double_operator != 1) { //연산자가 연속으로 들어오면 오류
                    pair_op = 0;
                    error = 1;
                    break;
                }

                enqueue(q, input);
                end = 1;
                pair_op--;
            }
            //괄호 확인
            else if (input == '(')
            {
                enqueue(q, input);
                pair_par++;
            }
            else if (input == ')')
            {
                enqueue(q, input);
                pair_par--;
            }
            //숫자 확인
            else if (input >= '0' && input <= '9')
            {
                double_operator = 0;
                enqueue(q, input);
                end = 0;
                pair_op++;
            }
            //공백 확인
            else if (input == ' ') {
                continue;
            }
            //이외의 문자
            else {
                pair_op = 0;
                error = 1;
                break;
            }

        }//while

        if (cnt == 0)   //입력값이 없으면(Enter이면)
        {
            printf("종료됨");
            break;
        }
        //입력 받는 동안 오류 발생한게 있는지 확인
        if (error == 1)
        {
            printf("Input error\n");
            while (input = getchar() != '\n');
            continue;
        }
        else if (pair_op != 1 || pair_par != 0 || end == 1)
        {
            printf("Input error\n");
            continue;
        }
        else    //오류 발생 없이 진행되면
        {
            Queue* postfix = (Queue*)malloc(sizeof(Queue));
            qinit(postfix);

            changeToPostfix(q, postfix);

            /*printf("postfix로 변환: ");
            while (QisEmpty(postfix) != 1)
            {
                printf("%c", dequeue(postfix));
            }
            printf("\n");*/

            Node* tree = makeTree(postfix);
            Node* check = makeNode();     //계산 과정에서 오류 발생하는지 확인
            check->data = 1;

            /*printf("트리 후위순환으로 출력: ");
            postorder(tree);
            printf("\n");*/

            int result = calculate(tree, check);
            if (check->data == 0)
            {
                continue;
            }
            printf("result: %d\n", result);
        }
        

    }//while    

    return 0;
}