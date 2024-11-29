#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
    #include <io.h>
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
        
        // Canonical 모드와 에코 비활성화
        newTermios.c_lflag &= ~(ICANON | ECHO);
        
        // Flow control(Ctrl+S, Ctrl+Q) 비활성화
        newTermios.c_iflag &= ~(IXON | IXOFF | IXANY);
                
        // 최소 입력 1바이트, 시간 제한 없음
        newTermios.c_cc[VMIN] = 1;
        newTermios.c_cc[VTIME] = 0;
        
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

#define BUFFER_SIZE 1024
#define FILENAMELENGTH 20
#define CTRLS 19
#define CTRLQ 17
#define CTRLF 6

#ifdef _WIN32
    #define UP 72
    #define LEFT 75
    #define RIGHT 77
    #define DOWN 80
    #define BACKSPACE 8
    #define END 79
    #define HOME 71
#else
    #define UP 65
    #define DOWN 66
    #define RIGHT 67
    #define LEFT 68
    #define BACKSPACE 127
    #define HOME 72
    #define END 70
#endif

/* ------------------------ STRUCT ------------------------ */
typedef struct node {   // Doubly linked List Node
    char text[BUFFER_SIZE];
    int idx;      // 현재 입력중인 인덱스 번호 저장
    int textLength;
    struct node* next;
    struct node* prev;
} Node;

typedef struct list {
    Node* head;
    Node* tail;
    Node* cur;
    int x;      // 커서 x좌표
    int y;      // 커서 y좌표
    int maxLine;    // 저장된 줄 수
} List;

/* ----------------------- FUNCTION ----------------------- */
Node* makeNewTextNode();                                // 새 노드 생성 및 초기화
void listInit(List* list);                              // 리스트 초기화
void listInsert(List* list, Node* newNode);             // 리스트에 노드 삽입
void textInsertFirstTime(List* list, char* str);        // 파일을 처음 열었을 때의 문자 삽입 함수 (화면 출력X)
void textInsert(List* list, char* str);                 // 노드에 텍스트 내용 삽입
void readFile(FILE* fp, List* list);                    // 처음 파일을 열 때 파일 내용 읽어오기
void showList(List* list);                              // 리스트 내용 화면에 출력
void editFile(FILE* fp, List* list, int newFileCheck);  // 파일 수정 및 단축키에 대한 동작   
void clearTerminal();                                   // 터미널 창 지우기
void printCursor(List* list);                           // 화면에 커서 출력
FILE* saveFile(FILE* fp, List* list, int* newCheck);    // 리스트 내용을 파일에 저장
void changeFileName(FILE* fp);                          // 파일명 변경

void moveToLeft(List* list);                            // 왼쪽 방향키 동작
void moveToRight(List* list);                           // 오른쪽 방향키 동작
void moveToUp(List* list);                              // 위쪽 방향키 동작
void moveToDown(List* list);                            // 아래쪽 방향키 동작
void moveToHome(List* list);                            // 홈키 동작
void moveToEnd(List* list);                             // 엔드키 동작
void delByBackspace(List* list);                        // backspace 동작

int findX(List* list);                                  // X 좌표 찾기
int tmpLineLength(List* list);                          // 현재 줄의 길이 반환
void eraseChar(List* list);                             // 문자 하나 지우기
void moveCursor(List* list, int x, int y);              // 커서 위치 이동

int getTerminalRows();                                  // 터미널 높이 반환
void moveCursorToBottom(void);                          // 커서를 터미널 맨 아래로 이동       
void getCursorPosition(int* row, int* col);             // 커서 위치 반환
void setCursorPosition(int row, int col);               // 커서 위치 설정   
void moveCursorToSecondLastLine(void);                  // 커서를 터미널 맨 아래에서 두번째로 이동
void printMessageBar(List* list);                       // 메시지바, 상태바 출력
int getTerminalCols();                                  // 터미널의 가로 길이 반환
void printStatusBar(List* list);                        // 상태바 출력

char fileName[FILENAMELENGTH] = "NoName";               // 파일명 기본값 "NoName"

/* ------------------------- MAIN ------------------------- */
int main(int argc, char* argv[]) {

    /* --------------------- INIT TERMINAL --------------------- */
    #ifdef _WIN32
    #else
        setupTerminal();
        atexit(resetTerminal); // 프로그램 종료 시 터미널 복원
    #endif

    FILE* fp = NULL;
    int newFileCheck = 0;
    List list; listInit(&list);

    listInsert(&list, makeNewTextNode());

    /* ----------------------- OPEN FILE ----------------------- */
    // 파일명 지정 X, 새 파일 생성 및 열기
    if(argc == 1) {
        fp = fopen("NoName", "w+");
        newFileCheck = 1;
    }
    // 사용자 지정 파일 열기
    else if(argc == 2) {
        strcpy(fileName, argv[1]);
        fp = fopen(fileName, "r+");
    }
    // 명령 오류
    else {
        printf("Command Error\n");
        return 1;
    }

    // 파일이 존재하지 않는 경우
    if (fp == NULL) {
        printf("The file does not exist.\n");
        return 1;
    }

    readFile(fp, &list);
    clearTerminal();
    showList(&list);
    printMessageBar(&list);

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
    newNode->idx = 0;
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

    list->x = 1;
    list->y = 1;
    list->maxLine = 1;
}

void listInsert(List* list, Node* newNode) {
    newNode->prev = list->cur;
    newNode->next = list->cur->next;

    list->cur->next->prev = newNode;
    list->cur->next = newNode;

    list->cur = newNode;
}

// 파일을 처음 열었을 때 List 구성하기 위한 문자 삽입 함수 (화면 출력X)
void textInsertFirstTime(List* list, char* str) {
    char ch;
    int i, j;
    int curTextLength = list->cur->textLength;
    int width = getTerminalCols();
    for (i = 0; i < strlen(str); i++) {
        ch = str[i];

        if (width - 2 <= tmpLineLength(list) && ch != '\n') {
            continue;
        }
        else if (list->maxLine > getTerminalRows() - 3) {
            delByBackspace(list);
            continue;
        }

        // 현재 노드 text의 끝에 문자 삽입
        if (list->cur->idx >= list->cur->textLength) {
            // text 크기를 초과하면 새 노드 만들기
            if (list->cur->textLength > BUFFER_SIZE - 2) {
                listInsert(list, makeNewTextNode());
            } 
        }
        // text의 크기 초과없이 중간에 문자 삽입
        else if (list->cur->textLength < BUFFER_SIZE - 1){
            // 입력위치부터 뒤에 문자들은 한칸씩 밀기
            for (j = list->cur->textLength; j > list->cur->idx; j--) {
                list->cur->text[j] = list->cur->text[j - 1];
            }
        }
        // text의 크기 초과 및 문자 중간 삽입 -> 새 노드 만들어서 문자 밀기
        else {
            listInsert(list, makeNewTextNode());
            list->cur = list->cur->prev;        // 입력 위치 유지하기 위해 cur 수정

            for (j = list->cur->idx; j < curTextLength; j++) {
                list->cur->next->text[list->cur->next->idx] = list->cur->text[j];
                list->cur->next->idx++; 
                list->cur->next->textLength++;
                list->cur->textLength--;
                list->cur->text[j] = '\0';
            }
        }

        list->cur->text[list->cur->idx] = ch;
        list->cur->idx++;
        list->cur->textLength++;

        // 커서 위치 수정
        if (ch == '\n') {
            moveCursor(list, 1, list->y+1);
            list->maxLine++;
        }
        else {
            moveCursor(list, list->x+1, list->y);
        }
    }
}

void textInsert(List* list, char* str) {
    char ch;
    int i, j;
    int curTextLength = list->cur->textLength;
    int width = getTerminalCols();

    for (i = 0; i < strlen(str); i++) {
        ch = str[i];

        if (width - 2 <= tmpLineLength(list) && ch != '\n') {
            int currentRow, currentCol;

            getCursorPosition(&currentRow, &currentCol);
            moveCursorToBottom();
            printf("The text is too long to display.                   ");
            setCursorPosition(currentRow, currentCol);
            continue;
        }
        else if (list->maxLine > getTerminalRows() - 3) {
            delByBackspace(list);
            showList(list);
            printMessageBar(list);

            int currentRow, currentCol;
            getCursorPosition(&currentRow, &currentCol);
            moveCursorToBottom();
            printf("End of terminal.                                   ");
            setCursorPosition(currentRow, currentCol);
            continue;
        }
        
        // 현재 노드 text의 끝에 문자 삽입
        if (list->cur->idx >= list->cur->textLength) {
            // text 크기를 초과하면 새 노드 만들기
            if (list->cur->textLength > BUFFER_SIZE - 2) {
                listInsert(list, makeNewTextNode());
            } 
        }
        // text의 크기 초과없이 중간에 문자 삽입
        else if (list->cur->textLength < BUFFER_SIZE - 1){
            // 입력위치부터 뒤에 문자들은 한칸씩 밀기
            for (j = list->cur->textLength; j > list->cur->idx; j--) {
                list->cur->text[j] = list->cur->text[j - 1];
            }
        }
        // text의 크기 초과 및 문자 중간 삽입 -> 새 노드 만들어서 문자 밀기
        else {
            listInsert(list, makeNewTextNode());
            list->cur = list->cur->prev;        // 입력 위치 유지하기 위해 cur 수정

            for (j = list->cur->idx; j < curTextLength; j++) {
                list->cur->next->text[list->cur->next->idx] = list->cur->text[j];
                list->cur->next->idx++; 
                list->cur->next->textLength++;
                list->cur->textLength--;
                list->cur->text[j] = '\0';
            }
        }

        list->cur->text[list->cur->idx] = ch;
        list->cur->idx++;
        list->cur->textLength++;

        // 커서 위치 수정
        if (ch == '\n') {
            moveCursor(list, 1, list->y+1);
            list->maxLine++;
        }
        else {
            moveCursor(list, list->x+1, list->y);
        }
        showList(list);
        printMessageBar(list);
    }
}


// 처음 파일을 열 때, 기존에 있던 파일 내용 읽어온 후 list에 저장
void readFile(FILE* fp, List* list) {
    char buffer[BUFFER_SIZE];
    while(fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        textInsertFirstTime(list, buffer);
    }
}

// list 내용을 화면에 출력
void showList(List* list) {
    clearTerminal();    // 파일 내용 출력하기 전에 터미널 지우기
    printf("\033[H");  // 커서를 화면 좌상단으로 이동

    Node* current = list->head->next;       // 파일의 처음부터 출력하기 위해 cur 초기화
    
    while (current != list->tail) {
        if(current->textLength > 0) {
            printf("%s", current->text);
        }
        current = current->next;
    }
    printCursor(list);
}

void printMessageBar(List* list) {
    int currentRow, currentCol;

    getCursorPosition(&currentRow, &currentCol);
    moveCursorToSecondLastLine();
    printStatusBar(list);
    printf("HELP: Ctrl-S = save | Ctrl-Q = quit | Ctrl-F = find");
    setCursorPosition(currentRow, currentCol);
}

// editFile() 따로 구현
#ifdef _WIN32
    void editFile(FILE* fp, List* list, int newFileCheck) {
        int ch;
        int saveCheck = 0;      // 0이면 수정 내용이 저장된 상태, 1이면 수정 내용이 저장되지 않은 상태
        char chStr[2] = {0};

        while(1) {
            ch = getch();
            
            if (ch == 224) {
                ch = getch();
                switch(ch) {
                    case HOME:
                        moveToHome(list);
                        break;
                    case END:
                        moveToEnd(list);
                        break;
                    case UP:
                        moveToUp(list);
                        break;
                    case DOWN:
                        moveToDown(list);
                        break;
                    case LEFT:
                        moveToLeft(list);
                        break;
                    case RIGHT:
                        moveToRight(list);
                        break;
                }
                showList(list);
                printMessageBar(list);
            }
            else if(ch == CTRLS) {
                showList(list);
                fp = saveFile(fp, list, &newFileCheck);
                saveCheck = 0;      // 파일 저장했음을 표시

                // 하단에 저장되었다는 메시지 출력
                int currentRow, currentCol;
                getCursorPosition(&currentRow, &currentCol);
                moveCursorToBottom();
                printMessageBar(list);
                printf("File has been saved                                ");
                setCursorPosition(currentRow, currentCol);
            }
            else if(ch == CTRLQ) {
                if (saveCheck == 0) {
                    break;
                }
                else {
                    int currentRow, currentCol;
                    getCursorPosition(&currentRow, &currentCol);    
                    moveCursorToBottom();
                    printf("Press Ctrl+Q to exit without saving                ");
                    setCursorPosition(currentRow, currentCol);
                    saveCheck = 0;
                    continue;
                }
            } 
            else if(ch == CTRLF) {
            }
            else if (ch == BACKSPACE) {
                delByBackspace(list);
                showList(list);
                printMessageBar(list);
                saveCheck = 1;      // 파일 수정했음을 표시
            }
            else {
                chStr[0] = (char)ch;
                
                // 윈도우에서는 엔터키가 '\r'로 입력됨
                if (ch == '\r') {
                    textInsert(list, "\n");
                }
                else {
                    textInsert(list, chStr);
                }
                saveCheck = 1;      // 파일 수정했음을 표시
            }
        }
    }   
#else
    void editFile(FILE* fp, List* list, int newFileCheck) {
        int ch;
        int saveCheck = 0;      // 0이면 수정 내용이 저장된 상태, 1이면 수정 내용이 저장되지 않은 상태
        char chStr[2] = {0};

        while(1) {
            ch = getchar();
            
            if (ch == 27) {
                ch = getchar();
                if (ch == 91) {
                    ch = getchar();
                    switch (ch) {
                        case HOME:  // 홈키
                            moveToHome(list);
                            break;
                        case END:   // 엔드키
                            moveToEnd(list);
                            break;
                        case UP: // 위 방향키
                            moveToUp(list);
                            break;
                        case DOWN: // 아래 방향키
                            moveToDown(list);
                            break;
                        case RIGHT: // 오른쪽 방향키
                            moveToRight(list);
                            break;
                        case LEFT: // 왼쪽 방향키
                            moveToLeft(list);
                            break;
                    }
                }
                showList(list);
                printMessageBar(list);
            }
            else if(ch == CTRLS) {
                showList(list);
                fp = saveFile(fp, list, &newFileCheck);
                saveCheck = 0;      // 파일 저장했음을 표시
                
                // 하단에 저장되었다는 메시지 출력
                int currentRow, currentCol;
                getCursorPosition(&currentRow, &currentCol);
                moveCursorToBottom();
                printMessageBar(list);
                printf("File has been saved                                ");
                setCursorPosition(currentRow, currentCol);
            }
            else if(ch == CTRLQ) {
                if (saveCheck == 0) {
                    break;
                }
                else {
                    // 하단에 저장하지 않고 나가려 한다는 메시지 출력
                    int currentRow, currentCol;
                    getCursorPosition(&currentRow, &currentCol);
                    moveCursorToBottom();
                    printf("Press Ctrl+Q to exit without saving                ");
                    setCursorPosition(currentRow, currentCol);
                    saveCheck = 0;
                }
            } 
            else if(ch == CTRLF) {
                printf("찾는 중입니다.\n");
            }
            else if (ch == BACKSPACE) {
                delByBackspace(list);
                showList(list);
                printMessageBar(list);
                saveCheck = 1;
            }
            else {
                chStr[0] = (char)ch;
                textInsert(list, chStr);
                saveCheck = 1;
            }
        }
    }   
#endif

void printCursor(List* list) {
    printf("\033[%d;%dH", list->y, list->x);
}

void clearTerminal() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

FILE* saveFile(FILE* fp, List* list, int* newCheck) {
    // 파일 포인터를 시작 위치로 이동
    rewind(fp);

    // 파일 내용 초기화
    #ifdef _WIN32
        _chsize(_fileno(fp), 0);
    #else
        ftruncate(fileno(fp), 0);
    #endif
    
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
        showList(list);
        *newCheck = 0;
    }

    return fp;
}

void changeFileName(FILE* fp) {
    char newFileName[FILENAMELENGTH];
    int currentRow, currentCol;

    #ifdef _WIN32
    #else
        struct termios old_tio, new_tio;

        // 현재 터미널 설정을 저장
        tcgetattr(STDIN_FILENO, &old_tio);
        new_tio = old_tio;
        
        // 에코 모드 활성화
        new_tio.c_lflag |= ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
    #endif

    fclose(fp);

    moveCursorToBottom();
    printf("Please enter the file name: ");

    // 파일명 입력받기
    if (fgets(newFileName, sizeof(newFileName), stdin) == NULL) {
        perror("File name input failed");
        exit(1);
    }

    // 줄바꿈 문자 제거
    size_t len = strlen(newFileName);
    if (len > 0 && newFileName[len - 1] == '\n') {
        newFileName[len - 1] = '\0';
    }

    // 입력받은 파일명으로 변경
    if (rename("NoName", newFileName) != 0) {
        perror("Failed to rename file");
        exit(1);
    }

    fp = fopen(newFileName, "r+");
    if (fp == NULL) {
        perror("Failed to open new file");
        exit(1);
    }

    #ifdef _WIN32
    #else
        setupTerminal();
        atexit(resetTerminal); // 프로그램 종료 시 터미널 복원
    #endif
}

// 현재 idx를 기준으로 앞에 있는 \n까지 거리 반환 (현재 idx의 x좌표 위치)
int findX(List* list) {
    Node* tmp = list->cur;
    int cnt = 1;        // x좌표 1부터 시작
    int i;

    while (tmp != list->head) {
        for (i = tmp->idx - 1; i >=0 ; i--) {
            if (tmp->text[i] == '\n') {
                return cnt;
            }
            cnt++;
        }

        // 현재 노드에 '\n' 없으면 prev로 이동해서 이어서 탐색
        tmp = tmp->prev;
        tmp->idx = tmp->textLength;
    }
    return cnt;
}

void moveCursor(List* list, int x, int y) {
    list->x = x;
    list->y = y;
}

void moveToLeft(List* list) {
    // 현재 노드 내에서 이동
    if (list->cur->idx > 0) {
        list->cur->idx--;

        // 커서 위치 수정
        if (list->cur->text[list->cur->idx] == '\n') {
            moveCursor(list, findX(list), list->y-1);
        }
        else {
            moveCursor(list, list->x-1, list->y);
        }
    }
    // 현재 위치가 text[0]이면, 이전노드로 이동
    else if (list->cur->prev != list->head) {
        list->cur = list->cur->prev; 
        list->cur->idx = list->cur->textLength - 1;

        // 커서 위치 수정
        if (list->cur->text[list->cur->idx] == '\n') {
            moveCursor(list, findX(list), list->y-1);
        }
        else {
            moveCursor(list, list->x-1, list->y);
        }
    }
}

// 현재 커서가 위치한 줄의 길이 반환
int tmpLineLength(List* list) {
    Node* tmp = list->cur;
    int cnt = findX(list);
    int i;

    while (tmp != list->tail) {
        for (i = tmp->idx; i < tmp->textLength; i++) {
            if (tmp->text[i] == '\n') {
                return cnt;
            }
            cnt++;
        }
        tmp = tmp->next;
    }
    return cnt;
}

void moveToRight(List* list) {
    // 현재 노드 내에서 이동
    if (list->cur->idx < list->cur->textLength - 1) {
        // 커서 위치 수정
        if (list->cur->text[list->cur->idx] == '\n') {
            moveCursor(list, 1, list->y+1);
        } 
        else {
            moveCursor(list, list->x+1, list->y);
        }

        list->cur->idx++;
    }
    // text의 끝에 있으면 다음 노드로 이동
    else if (list->cur->next != list->tail) {
        char ch = list->cur->text[list->cur->idx];      // 이동 전 text[idx] 값 저장
        list->cur = list->cur->next;
        list->cur->idx = 0;

        // 커서 위치 수정
        if (list->cur->textLength > 0) {
            if (ch == '\n') {
                moveCursor(list, 1, list->y+1);
            }
            else {
                moveCursor(list, list->x+1, list->y);
            }
        }

        if (ch == '\0') {
            list->cur->idx++;
        }
    }
    // 파일 가장 끝으로 이동
    else if (list->cur->next == list->tail && list->cur->idx == list->cur->textLength - 1) {
        list->cur->idx++;

        // 커서 위치 수정
        if (list->cur->text[list->cur->idx - 1] == '\n') {
            moveCursor(list, 1, list->y+1);
        } 
        else {
            moveCursor(list, list->x+1, list->y);
        }
    }
}

void moveToUp(List* list) {
    int curX = list->x;     // 이동 전 x좌표 저장
    int moveCnt;    // 윗줄로 이동 후, 왼쪽으로 이동할 횟수
    int i;

    // 첫번째 줄이 아니면
    if (list->y > 1) {
        // 윗 줄의 끝으로 이동
        for(i = 0; i < curX; i++) {
            moveToLeft(list);
        }
        // // x좌표에 해당하는 idx 찾아가기
        moveCnt = list->x - curX;
        if (list->x > curX) {
            for (i = 0; i < moveCnt; i++) {
                moveToLeft(list);
            }
        }
    } 
    else {
        // 첫 번째 줄일 경우 파일의 처음으로 이동
        moveCursor(list, 1, 1);
        list->cur = list->head->next;
        list->cur->idx = 0;
    }
}

void moveToDown(List* list) {
    int curX = list->x;     // 이동 전 x좌표 저장
    int i;
    int nextLineLength;

    // 마지막 줄이 아니면
    if (list->y < list->maxLine) {
        // 현재 줄의 끝으로 이동
        while (list->cur->text[list->cur->idx] != '\n') {
            moveToRight(list);
        }

        // curX 찾아가기. curX까지 가는 도중에 '\n' 있으면 멈춤
        for (i = 0; i < curX; i++) {
            moveToRight(list);
            if (list->cur->text[list->cur->idx] == '\n') {
                break;
            }
        }
    }
    // 마지막줄이면 파일 끝으로 이동
    else {
        list->cur = list->tail->prev;
        list->cur->idx = list->cur->textLength;
        moveCursor(list, findX(list), list->y);
    }
}

void moveToHome(List* list) {
    list->cur = list->head->next;
    list->cur->idx = 0;

    moveCursor(list, 1, 1);
}

void moveToEnd(List* list) {
    list->cur = list->tail->prev;
    list->cur->idx = list->cur->textLength;

    moveCursor(list, findX(list), list->maxLine);
}

void delByBackspace(List* list) {
    // 지울 문자로 idx 수정
    if (list->cur->idx == 0) {      // 현재 위치가 text[0]이면 이전 노드의 끝으로 이동
        if (list->cur->prev != list->head) {
            list->cur = list->cur->prev;
            list->cur->idx = list->cur->textLength - 1;
        }
        else {      // 현재 위치가 파일의 가장 처음이면 아무 일도 일어나지 않음
            return;
        }
    }
    else {
        list->cur->idx--;      // idx는 현재 입력할 위치를 저장하고 있으므로, 이전 위치로 수정
    }

    if (list->cur->idx > 0) {
        eraseChar(list);
    }
    // text의 0번째이고, 이전노드가 head가 아니면 문자 지운 후 cur를 이전노드로 변경
    else if (list->cur->prev != list->head) {
        eraseChar(list);
        list->cur->idx = list->cur->textLength;
    }
    // text의 0번째이고, 이전노드가 head이면 문자 지우기만 하기
    else {
        eraseChar(list);
        list->cur->idx = 0;
    }
}

void eraseChar(List* list) {
    int tmpIdx = list->cur->idx;

    // 커서 값 변경
    if (list->cur->text[tmpIdx] == '\n') {
        moveCursor(list, findX(list), list->y-1);
        list->maxLine--;
    }
    else {
        moveCursor(list, list->x-1, list->y);
    }

    // 문자 하나 지우면 뒤에 문자들은 한 칸씩 당겨오기 (해당 노드 내에서만 당겨옴)
    while (tmpIdx < list->cur->textLength - 1) {
        list->cur->text[tmpIdx] = list->cur->text[tmpIdx + 1];
        tmpIdx++;
    }

    list->cur->text[tmpIdx] = '\0';
    list->cur->textLength--;
}

int getTerminalRows() {
    #ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
        return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    #else
        struct winsize w;
        ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
        return w.ws_row;
    #endif
}

void moveCursorToBottom(void) {
    #ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        GetConsoleScreenBufferInfo(hConsole, &csbi);
        COORD pos = {0, csbi.srWindow.Bottom};
        SetConsoleCursorPosition(hConsole, pos);
    #else
        printf("\033[%d;0H", getTerminalRows());
    #endif
}

void getCursorPosition(int* row, int* col) {
    #ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
        *row = csbi.dwCursorPosition.Y;
        *col = csbi.dwCursorPosition.X;
    #else
        char buf[32];
        unsigned int i = 0;
        printf("\033[6n");
        for (i = 0; i < sizeof(buf) - 1; i++) {
            buf[i] = getchar();
            if (buf[i] == 'R') break;
        }
        buf[i] = '\0';
        sscanf(buf, "\033[%d;%dR", row, col);
    #endif
}

void setCursorPosition(int row, int col) {
    #ifdef _WIN32
        COORD pos = {col, row};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    #else
        printf("\033[%d;%dH", row, col);
    #endif
}

void moveCursorToSecondLastLine(void) {
    #ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
            COORD pos = {0, csbi.srWindow.Bottom - 1}; // 아래에서 두 번째 줄로 이동
            SetConsoleCursorPosition(hConsole, pos);
        } 
        else {
            printf("Error: Unable to get console buffer info.\n");
        }
    #else
        struct winsize w;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) != -1) {
            printf("\033[%d;1H", w.ws_row - 1); // 아래에서 두 번째 줄의 첫 번째 열로 이동
        } 
        else {
            perror("Error: Unable to get terminal size");
        }
    #endif
}

int getTerminalCols() {
    #ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
            return csbi.srWindow.Right - csbi.srWindow.Left + 1;
        } 
        else {
            return 80; // 기본값
        }
    #else
        struct winsize w;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
            return w.ws_col;
        } 
        else {
            return 80; // 기본값
        }
    #endif
}

void printStatusBar(List* list) {
    int termCols = getTerminalCols();
    char statusBar[512];
    int padding;

    // 상태바 내용 생성
    snprintf(statusBar, sizeof(statusBar), "[%s] - %d lines | %d/%d", 
    fileName, list->maxLine, list->x, list->y);

    // 필요한 공백 계산
    padding = termCols - strlen(statusBar);
    if (padding < 0) {
        padding = 0; // 상태바가 터미널보다 길때 문장이 잘리지 않도록
    }

    // 상태바 출력
    printf("\033[7m%s%*s\033[0m\n", statusBar, padding, "");    // 반전 색으로 출력
}