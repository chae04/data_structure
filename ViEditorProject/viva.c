#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
// #include <ncurses.h>

#define BUFFER_SIZE 1024

/* ------------------------ STRUCT ------------------------ */

typedef struct node {   // Doubly linked List Node
    char* text;
    int x;      // 열
    int y;      // 행 (근데 list에서 열번호를 저장하면 이게 필요할까? 생각해보기)
    struct node* next;
    struct node* prev;
} Node;

typedef struct list {
    Node* head;
    Node* tail;
    Node* cur;
    int numOfLine;  // 몇 행인지
} List;

/* ----------------------- FUNCTION ----------------------- */

Node* makeNewTextNode();
void listInit(List* list);
void showFile(FILE* fp, List* dbList);
void editFile(FILE* fp, int newFileCheck);
void clearTerminal();
FILE* saveFile(FILE* fp, char buffer[], int newFileCheck);

/* ------------------------- MAIN ------------------------- */

int main(int argc, char* argv[]) {
    FILE* fp = NULL;
    int newFileCheck = 0;
    List list;
    listInit(&list);
    makeNewTextNode();

    /* ----------------------- OPEN FILE ----------------------- */
    // 파일명 지정 X, 새 파일 생성 및 열기
    if(argc == 1) {
        fp = fopen("NoName", "w+");
        newFileCheck = 1;
    }
    // 사용자 지정 파일 열기
    else if(argc == 2) {
        fp = fopen(argv[1], "r+");
        // 사용자 지정 파일이 존재하지 않으면 해당 이름의 파일 생성 및 열기
        if(fp == NULL)
            fp = fopen(argv[1], "w+");
    }
    // 명령 오류
    else {
        printf("Command Error\n");
        return 1;
    }

    /* ----------------------- SHOW FILE ----------------------- */
    clearTerminal();
    showFile(fp, &list);

    /* ----------------------- EDIT FILE ----------------------- */
    editFile(fp, newFileCheck);
    clearTerminal();





    fclose(fp);
    return 0;
}

/* ----------------------- FUNCTION ----------------------- */

Node* makeNewTextNode() {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->next = NULL;
    newNode->prev = NULL;
    newNode->x = 0;
    newNode->y = 0;
    newNode->text = (char*)calloc(BUFFER_SIZE, sizeof(char));      // 할당된 메모리 공간 '\0'으로 초기화

    return newNode;
}

void listInit(List* list) {
    list->head = makeNewTextNode();
    list->tail = makeNewTextNode();

    list->head->next = list->tail;
    list->head->prev = NULL;

    list->tail->next = NULL;
    list->tail->prev = list->head;

    list->cur = list->head;

    list->numOfLine = 0;
}

// 실행 후 커서는 파일 끝에 위치
void showFile(FILE* fp, List* list) {
    char buffer[BUFFER_SIZE] = {0};
    rewind(fp);
    while (fgets(list->cur->text, sizeof(BUFFER_SIZE), fp) != NULL) {
        printf("%s", buffer);
    }
}

void editFile(FILE* fp, int newFileCheck) {
    char buffer[BUFFER_SIZE] = {0};
    int bufferIdx = 0;
    int ch;
    int warning = 0;

    while(1) {
        ch = getchar();
        if(ch == 7) {       // 일단 임의로 ctrl+g, 원래는 ctrl+s(19)
            printf("저장되었습니다.\n");
            fp = saveFile(fp, buffer, newFileCheck);
            bufferIdx = 0;
        }
        else if(ch == 24) {      // 일단 임의로 ctrl+x, 원래는 ctrl+q(17)
            printf("종료되었습니다.\n");
            break;
        }
        else if(ch == 6) {  // ctrl-f
            printf("찾는 중입니다.\n");
        }
        else if(bufferIdx < BUFFER_SIZE - 1) {
            buffer[bufferIdx++] = ch;
        }
        else if(!warning) {
            printf("입력 가능 길이를 초과하였습니다. 저장 후 다시 입력해주십시오.");
            warning = 1;
        }
    }
}   

void clearTerminal() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

FILE* saveFile(FILE* fp, char buffer[], int newCheck) {
    char newFileName[20];
    fseek(fp, 0, SEEK_END);
    fprintf(fp, "%s", buffer);
    fflush(fp);

    if (newCheck == 1) {
        printf("\nPlease enter the file name : ");
        fgets(newFileName, sizeof(newFileName), stdin);

        // 개행문자 제거
        size_t len = strlen(newFileName);
        if (len > 0 && newFileName[len - 1] == '\n') {
            newFileName[len - 1] = '\0';
        }

        fclose(fp);
        if (rename("NoName", newFileName) == 0) {
            printf("파일명이 '%s'로 변경되었습니다.\n", newFileName);
        } 
        else {
            perror("파일명 변경 실패");
        }
        fp = fopen(newFileName, "r+"); // 파일을 새 이름으로 다시 열기
    }

    return fp;
}