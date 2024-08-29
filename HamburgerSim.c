#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "CircularQueue.h"

#define _CUS_COME_TEAM 15       // 고객의 주문 간격: 초 단위

#define CHE_BUR 0       // 치즈버거 상수
#define BUL_BUR 1       // 불고기버거 상수
#define DUB_BUR 2       // 더블버거 상수

#define CHE_TEAM 12     // 치즈버거 제작 시간: 초 단위
#define BUL_TEAM 15     // 불고기버거 제작 시간: 초 단위
#define DUB_TEAM 24     // 더블버거 제작 시간: 초 단위

int main() {
    int makeProc = 0;       // 햄버거 제작 진행상황
    int cheOrder=0, bulOrder=0, dubOrder=0;
    int sec;

    Queue que;
    QueueInit(&que);
    srand(time(NULL));

    // 아래 for문의 1회 회전은 1초의 시간 흐름을 의미함
    for(sec=0; sec<3600; sec++) {
        if(sec % _CUS_COME_TEAM == 0) {             // _CUS_COME_TEAM 초에 1회씩 TURE가 된다.
            switch(rand() % 3) {                    // CHE_BUR, BUL_BUR, DUB_BUR 중 랜덤 선택
                case CHE_BUR:
                    Enqueue(&que, CHE_TEAM);        // 치즈버거 주문 후 대기실로 이동
                    cheOrder++;
                    break;
                case BUL_BUR:
                    Enqueue(&que, BUL_TEAM);        // 불고기버거 주문 후 대기실로 이동
                    bulOrder++;
                    break;
                case DUB_BUR:
                    Enqueue(&que, DUB_TEAM);        // 더블버거 주문 후 대기실로 이동
                    dubOrder++;
                    break;
            }
        }

        if(makeProc <= 0 && !QIsEmpty(&que)) {
            makeProc = Dequeue(&que);
        }

        makeProc--;         // makeProc == 0이면, 버거가 완성되었다는 의미
    }

    printf("Simulation Report!\n");
    printf(" - Cheese burger: %d\n", cheOrder);
    printf(" - Bulgogi burger: %d\n", bulOrder);
    printf(" - Double burger: %d\n", dubOrder);
    printf(" - Waiting room size: %d\n", QUE_LEN);
    return 0;
}