#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// #ifdef _WIN32
//         #include <pdcurses.h>
//     #else
//         #include <ncurses.h>
//     #endif

#define BUFFER_SIZE 5
#define FILENAMELENGTH 20
#define UP 0x48
#define LEFT 0x4B
#define RIGHT 0x4D
#define DOWN 0x50
#define SPACE 0x20

/* ------------------------ STRUCT ------------------------ */

typedef struct node {   // Doubly linked List Node
    char text[BUFFER_SIZE];
    int x;      // 열
    int y;      // 행
    int textLength;
    struct node* next;
    struct node* prev;
} Node;

typedef struct list {
    Node* head;
    Node* tail;
    Node* cur;
} List;

/* ----------------------- FUNCTION ----------------------- */

Node* makeNewTextNode();    // 새 노드 생성 및 초기화
void listInit(List* list);  // 리스트 초기화
void listInsert(List* list, Node* newNode);     // 리스트에 노드 삽입
void textInsert(List* list, char* str);         // 노드에 텍스트 내용 삽입
void readFile(FILE* fp, List* list);            // 처음 파일을 열 때 파일 내용 읽어오기
void showFile(FILE* fp, List* dbList);          // 리스트 내용 화면에 출력
void editFile(FILE* fp, List* list, int newFileCheck);
void clearTerminal();
FILE* saveFile(FILE* fp, char buffer[], int newFileCheck);

/* ------------------------- MAIN ------------------------- */

int main(int argc, char* argv[]) {

    // initscr(); // curses 환경 초기화
    // cbreak();  // 입력 버퍼 없이 바로 입력을 처리
    // noecho();  // 입력된 문자를 화면에 표시하지 않음

    FILE* fp = NULL;
    int newFileCheck = 0;
    List list;
    listInit(&list);
    listInsert(&list, makeNewTextNode());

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
    readFile(fp, &list);
    showFile(fp, &list);

    /* ----------------------- EDIT FILE ----------------------- */
    editFile(fp, &list, newFileCheck);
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
    newNode->textLength = 0;
    memset(newNode->text, 0, BUFFER_SIZE);      // text 배열 초기화

    return newNode;
}

void listInit(List* list) {
    // dummy node 사용해서 리스트 조작하기 쉽도록
    list->head = makeNewTextNode();
    list->tail = makeNewTextNode();

    list->head->next = list->tail;
    list->head->prev = NULL;

    list->tail->next = NULL;
    list->tail->prev = list->head;

    list->cur = list->head;
}

void listInsert(List* list, Node* newNode) {
    newNode->prev = list->cur;
    newNode->next = list->cur->next;

    list->cur->next->prev = newNode;
    list->cur->next = newNode;

    list->cur = newNode;
}

void textInsert(List* list, char* str) {
    char ch;
    for (int i = 0; i < strlen(str); i++) {
        ch = str[i];

        // 더 간략화 할 수 있을 것 같음
        // if (list->cur->text >= BUFFER_SIZE - 1) {
        //     Node* newNode = makeNewTextNode();
        //     listInsert(list, newNode);
        //     list->cur->textLength = 0;
        // }
        // text 크기를 초과하지 않으면 이어서 ch 추가
        if (list->cur->textLength < BUFFER_SIZE - 1) {
            list->cur->text[list->cur->textLength] = ch;
            list->cur->textLength++;
            // printf("%c 입력\n", ch);
        }
        // text 크기를 초과하면 새 노드를 만든 후 해당 노드에 ch 추가
        else {
            // printf("새 노드 생성\n");
            Node* newNode = makeNewTextNode();
            newNode->text[0] = ch; // 새로운 노드에 첫 문자 추가
            newNode->textLength = 1; // 텍스트 길이 업데이트
            listInsert(list, newNode);
        }

        // 커서 위치를 저장할 x, y 값 변경
        list->cur->x++;
        if (ch == '\n') {
            list->cur->y++;
        }
    }
}

// 처음 파일을 열 때, 기존에 있던 파일 내용 읽어온 후 list에 저장
void readFile(FILE* fp, List* list) {
    char buffer[BUFFER_SIZE];
    while(fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        textInsert(list, buffer);
    }
    rewind(fp); // 파일 포인터 처음으로 되돌리기

}

// list 내용을 화면에 출력
void showFile(FILE* fp, List* list) {
    list->cur = list->head->next;       // 파일의 처음부터 출력하기 위해 cur 초기화
    
    if (list->cur == list->tail) {
        printf("cur랑 tail이랑 같음\n");
    }
    while (list->cur != list->tail) {
        if(list->cur->textLength > 0) {
            printf("%s", list->cur->text);
        }
        list->cur = list->cur->next;
    }
    // rewind(fp);     // 실행 후 커서는 파일 끝에 위치
}

void editFile(FILE* fp, List* list, int newFileCheck) {
    char buffer[BUFFER_SIZE] = {0};
    int bufferIdx = 0;
    int ch;
    char chStr[2] = {0};
    int warning = 0;

    while(1) {
        ch = getchar();
        if(ch == 7) {       // 일단 임의로 ctrl+g, 원래는 ctrl+s(19)
            printf("저장되었습니다.\n");
            fp = saveFile(fp, buffer, newFileCheck);
            // bufferIdx = 0;
        }
        else if(ch == 24) {      // 일단 임의로 ctrl+x, 원래는 ctrl+q(17)
            printf("종료되었습니다.\n");
            break;
        } 
        else if(ch == 6) {  // ctrl-f
            printf("찾는 중입니다.\n");
        }
        // else if(bufferIdx < BUFFER_SIZE - 1) {
        //     buffer[bufferIdx++] = ch;
        // }
        else {
            buffer[0] = (char)ch;
            textInsert(list, buffer);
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
    char newFileName[FILENAMELENGTH];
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

void moveCurser() {

}