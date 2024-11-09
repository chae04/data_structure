#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
// #include "curses.h"
// #include <pdcurses.h>

#ifdef _WIN32
    #include <windows.h>

    HANDLE hConsole;
    DWORD originalConsoleMode;

   void setupTerminal() {
        // 출력 핸들 설정
        HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hConsoleOutput == INVALID_HANDLE_VALUE) {
            perror("출력 콘솔 핸들 가져오기 실패");
            exit(1);
        }

        // 입력 핸들 설정
        hConsole = GetStdHandle(STD_INPUT_HANDLE);
        if (hConsole == INVALID_HANDLE_VALUE) {
            perror("입력 콘솔 핸들 가져오기 실패");
            exit(1);
        }

        // 현재 입력 모드 저장
        if (!GetConsoleMode(hConsole, &originalConsoleMode)) {
            perror("콘솔 모드 가져오기 실패");
            exit(1);
        }

        // 새로운 입력 모드 설정 (에코 비활성화)
        DWORD newConsoleMode = originalConsoleMode & 
                            ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_PROCESSED_INPUT);
        if (!SetConsoleMode(hConsole, newConsoleMode)) {
            perror("콘솔 모드 설정 실패");
            exit(1);
        }
    }

    void resetTerminal() {
        if (!SetConsoleMode(hConsole, originalConsoleMode)) {
            perror("콘솔 모드 복원 실패");
        }
    }
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/ioctl.h>
    struct termios originalTermios;

    void setupTerminal() {
        struct termios newTermios;
        if (tcgetattr(STDIN_FILENO, &originalTermios) == -1) {
            perror("tcgetattr 실패");
            exit(1);
        }
        newTermios = originalTermios;
        newTermios.c_lflag &= ~(ICANON | ECHO); // Canonical 모드와 에코 비활성화
        newTermios.c_cc[VMIN] = 1;              // 최소 입력 1바이트
        newTermios.c_cc[VTIME] = 0;             // 시간 제한 없음
        if (tcsetattr(STDIN_FILENO, TCSANOW, &newTermios) == -1) {
            perror("tcsetattr 실패");
            exit(1);
        }
    }

    void resetTerminal() {
        if (tcsetattr(STDIN_FILENO, TCSANOW, &originalTermios) == -1) {
            perror("터미널 설정 복원 실패");
        }
    }
#endif

#define BUFFER_SIZE 5
#define FILENAMELENGTH 20
#define UP 0x48
#define LEFT 0x4B
#define RIGHT 0x4D
#define DOWN 0x50
#define SPACE 0x20
#define CTRLG 7 //19
#define CTRLX 24 //17
#define CTRLF 6
#define BACKSPACE1 127
#define BACKSPACE2 8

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

Node* makeNewTextNode();                                // 새 노드 생성 및 초기화
void listInit(List* list);                              // 리스트 초기화
void listInsert(List* list, Node* newNode);             // 리스트에 노드 삽입
void textInsert(List* list, char* str);                 // 노드에 텍스트 내용 삽입
void readFile(FILE* fp, List* list);                    // 처음 파일을 열 때 파일 내용 읽어오기
void showFile(FILE* fp, List* dbList);                  // 리스트 내용 화면에 출력
void editFile(FILE* fp, List* list, int newFileCheck);  // 파일 수정 및 단축키에 대한 동작   
void clearTerminal();                                   // 터미널 창 지우기
FILE* saveFile(FILE* fp, List* list, int* newCheck);    // 리스트 내용을 파일에 저장
void changeFileName(FILE* fp);                          // 파일명 변경
void moveToLeft(List* list);                            // 왼쪽 방향키 동작
void moveToRight(List* list);                           // 오른쪽 방향키 동작
void delByBackspace(List* list);                        // backspace 동작
void eraseChar(List* list);                             // 문자 하나 지우기

void showMessageBar(const char* message);               // 메시지바 출력
void setupFixedMessageBar(const char* message);         // 메시지바 고정

/* ------------------------- MAIN ------------------------- */

int main(int argc, char* argv[]) {
    setupTerminal(); // 터미널 설정
    atexit(resetTerminal); // 프로그램 종료 시 복원

    setupFixedMessageBar("Ctrl+G: Save | Ctrl+X: Exit | Ctrl+F: Find");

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
    readFile(fp, &list);
    showFile(fp, &list);

    /* ----------------------- EDIT FILE ----------------------- */
    editFile(fp, &list, newFileCheck);
    clearTerminal();



    fclose(fp);

    // curses 환경 종료
    // endwin();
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
    list->head = (Node*)malloc(sizeof(Node));
    list->tail = (Node*)malloc(sizeof(Node));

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

        // text 크기를 초과하면 새 노드 만들기
        if (list->cur->textLength >= BUFFER_SIZE - 1) {
            listInsert(list, makeNewTextNode());
            // 커서 이동 어케 하지.. 일단 패스ㅎㅎ x,y좌표 수정 코드 넣기
        }

        list->cur->text[list->cur->x] = ch;
        list->cur->x++;
        list->cur->textLength++;
    }
}


// 처음 파일을 열 때, 기존에 있던 파일 내용 읽어온 후 list에 저장
void readFile(FILE* fp, List* list) {
    char buffer[BUFFER_SIZE];
    while(fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        textInsert(list, buffer);
    }
    // rewind(fp); // 파일 포인터 처음으로 되돌리기
}

// list 내용을 화면에 출력
void showFile(FILE* fp, List* list) {
    clearTerminal();    // 파일 내용 출력하기 전에 터미널 지우기

    Node* current = list->head->next;       // 파일의 처음부터 출력하기 위해 cur 초기화
    
    while (current != list->tail) {
        if(current->textLength > 0) {
            printf("%s", current->text);
        }
        current = current->next;
    }
    // rewind(fp);     // 실행 후 커서는 파일 끝에 위치
}

void editFile(FILE* fp, List* list, int newFileCheck) {
    int ch;
    char chStr[2] = {0};

    while(1) {
        ch = getchar();
        
        if (ch == 27) { // ESC 입력
            ch = getchar();
            if (ch == 91) { // '[' 입력
                ch = getchar();
                switch (ch) {
                    case 'A': // 위 방향키
                        printf("위 방향키 입력\n");
                        break;
                    case 'B': // 아래 방향키
                        printf("아래 방향키 입력\n");
                        break;
                    case 'C': // 오른쪽 방향키
                        printf("오른쪽 방향키 입력\n");
                        break;
                    case 'D': // 왼쪽 방향키
                        moveToLeft(list);
                        break;
                    default:
                        printf("알 수 없는 ESC 시퀀스\n");
                        break;
                }
            }
        }
        else if(ch == CTRLG) {       // 일단 임의로 ctrl+g, 원래는 ctrl+s(19)
            fp = saveFile(fp, list, &newFileCheck);
            showFile(fp, list);
            // bufferIdx = 0;
        }
        else if(ch == CTRLX) {      // 일단 임의로 ctrl+x, 원래는 ctrl+q(17)
            break;
        } 
        else if(ch == CTRLF) {  // ctrl-f
            printf("찾는 중입니다.\n");
        }
        // else if(bufferIdx < BUFFER_SIZE - 1) {
        //     buffer[bufferIdx++] = ch;
        // }
        else if (ch == BACKSPACE1 || ch == BACKSPACE2) {
            delByBackspace(list);
            showFile(fp, list);
        }
        else {
            chStr[0] = (char)ch;
            textInsert(list, chStr);
            // printf("%c", ch);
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

FILE* saveFile(FILE* fp, List* list, int* newCheck) {
    // 파일을 쓰기모드로 다시 열어서 내용 초기화
    fclose(fp);
    fp = fopen("NoName", "w+");
    if (!fp) {
        perror("파일 초기화 실패");
        exit(1);
    }
    
    // 리스트 내용을 파일에 저장
    Node* current = list->head->next;
    while (current != list->tail) {
        fputs(current->text, fp);
        current = current->next;
    }
    fflush(fp); // 파일에 버퍼 내용을 강제로 기록

    // 새 파일이면 사용자로부터 파일명 입력받고, 변경하기
    if (*newCheck == 1) {
        changeFileName(fp);
        *newCheck = 0;
    }

    return fp;
}


void changeFileName(FILE* fp) {
    char newFileName[FILENAMELENGTH];

    fclose(fp); // 파일 포인터 닫기
    
    printf("Please enter the file name: ");

    // 입력 버퍼 비우기
    int c;
    while ((c = getchar()) != '\n') {}

    // 파일명 입력받기
    fgets(newFileName, sizeof(newFileName), stdin);

    // 개행 문자 제거
    size_t len = strlen(newFileName);
    if (len > 0 && newFileName[len - 1] == '\n') {
        newFileName[len - 1] = '\0';
    }

    rename("NoName", newFileName);
    
    // 새 파일 이름으로 다시 열기
    fp = fopen(newFileName, "r+");
    if (fp == NULL) {
        perror("새 파일 열기 실패");
        exit(1); // 열기 실패 시 프로그램 종료
    }
}

void moveToLeft(List* list) {
    if (list->cur->x == 0) {
        if (list->cur->prev != list->head) {
            list->cur = list->cur->prev;
            list->cur->x = list->cur->textLength - 1;
            // 현재 위치의 문자가 '\n'이면 x를 한번더 감소시킴
            if (list->cur->text[list->cur->x] == '\n') {
                list->cur->x--;
            }
        }
        // list->cur->prev == list->head 이면 아무일도 일어나지 않음
    }
    else {
        list->cur->x--;
        // 현재 위치의 문자가 '\n'이면 x를 한번더 감소시킴
        if (list->cur->text[list->cur->x] == '\n') {
            list->cur->x--;
        }
    }
}

void moveToRight(List* list) {
    list->cur->x++;
}

void showMessageBar(const char* message) {
    #ifndef _WIN32
        struct winsize w;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
            perror("터미널 크기 확인 실패");
            return;
        }
        // 메시지 바를 터미널 마지막 줄에 출력
        printf("\033[%d;1H\033[K%s", w.ws_row, message); // 커서를 가장 아래로 이동 후 메시지 출력
        printf("\033[%d;1H", w.ws_row); // 커서를 메시지 바로 아래로 이동
    #else
        // Windows는 고정 메시지 바 구현이 제한적이므로 간단히 하단에 출력
        printf("\n%s\n", message);
    #endif
    fflush(stdout);
}

void setupFixedMessageBar(const char* message) {
    // 프로그램 실행 중 메시지 바를 항상 표시
    printf("\033[2J\033[H"); // 터미널 전체 지우기 및 커서를 초기화
    showMessageBar(message);
}

void delByBackspace(List* list) {
    if (list->cur->x > 0) {
        eraseChar(list);
    }
    // text의 0번째이고, 이전노드가 head가 아니면 문자 지운 후 cur를 이전노드로 변경
    else if (list->cur->prev != list->head) {
        eraseChar(list);
        
        // 현재 노드가 비었기 때문에 노드 삭제, cur 수정
        Node* tmp = list->cur;
        tmp->prev->next = tmp->next;
        tmp->next->prev = tmp->prev;
        list->cur = list->cur->prev;
        free(tmp);

        list->cur->x = list->cur->textLength - 1;
    }
    // text의 0번째이고, 이전노드가 head이면 문자 지우기만 하기
    else {
        eraseChar(list);
        list->cur->x = 0;
    }
}

void eraseChar(List* list) {
    int tmp = list->cur->x;

    // text의 끝에서 하나 지우면
    if (tmp < list->cur->textLength - 1) {
         while (tmp < list->cur->textLength) {
            list->cur->text[tmp] = list->cur->text[tmp + 1];
            tmp++;
        }
    }

    list->cur->text[tmp] = '\0';
    list->cur->x--; // 문자 입력 위치 수정
    list->cur->textLength--;

    if (list->cur->textLength == 0) {

    }
}