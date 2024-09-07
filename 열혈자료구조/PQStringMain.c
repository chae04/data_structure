#include <stdio.h>
#include <string.h>
#include "PriorityQueue.h"

int DataPriorityComp(char* str1, char* str2) {
    return strlen(str2) - strlen(str1);         // 문자열의 길이가 짧을수록 우선순위가 높다.
}

int main() {
    PQueue pq;
    PQueueInit(&pq, DataPriorityComp);

    PEnqueue(&pq, "Good morning");
    PEnqueue(&pq, "I am a boy");
    PEnqueue(&pq, "Priority Queue");
    PEnqueue(&pq, "Do you like coffee");
    PEnqueue(&pq, "I am so happy");

    while(!PQIsEmpty(&pq))
        printf("%s\n", PDequeue(&pq));

    return 0;
}