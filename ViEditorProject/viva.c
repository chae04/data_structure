#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <iostream>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <ncurses.h>
    
    // #undef getch
    // char getch() {
    //     struct termios oldt, newt;
    //     char ch;
    //     tcgetattr(STDIN_FILENO, &oldt); // 현재 터미널 설정을 oldt에 저장
    //     newt = oldt; // 새로운 설정을 oldt로 초기화
    //     newt.c_lflag &= ~(ICANON | ECHO); // ICANON과 ECHO 플래그를 비활성화
    //     tcsetattr(STDIN_FILENO, TCSANOW, &newt); // 새로운 설정을 터미널에 적용
    //     ch = getchar(); // 문자 입력 대기 및 저장
    //     tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // 원래 설정으로 복구
    //     return ch; // 입력된 문자 반환
    // }

#endif

#define BUFFER_SIZE 1024

// 함수 ----------------------------------------------------------

void clearTerminal();                                       // 창 지우기
void showFile(FILE* fp);                                    // 파일 내용 보기
void editFile(FILE* fp, int newCheck);                      // 파일 편집하기
void saveFile(FILE* fp, char buffer[], int newCheck);       // 파일 저장하기
void quitFile(FILE* fp);                                    // 종료하기
void find(FILE* fp);                                        // 탐색하기

// --------------------------------------------------------------

int main(int argc, char* argv[]) {
    FILE* fp = NULL;
    int ch;
    int newCheck = 0;   // 새 파일을 열었는지 확인하는 변수. 1이면 파일 이름 입력받도록 함

    // 파일 열기 --------------------------------------------------
    if(argc == 1) {   // 파일명 지정하지 않고 실행하면, 새 파일 열기
        fp = fopen("No Name.c", "w+");
        newCheck = 1;
    }
    else if(argc == 2) {    // 파일명을 지정하고 실행하면, 해당 파일 열기
        fp = fopen(argv[1], "r+");
        if(fp == NULL)
            fp = fopen(argv[1], "w+");
    }
    else {
        printf("Command error\n");
        return 1;
    }

    if(fp == NULL) {    // 파일 열기 실패하면
        printf("Failed to open file\n");
        return 1;
    }
    
    // system("./viva > /dev/null 2>&1");      // 파일을 열고 편집하는 동안, 프롬프트 숨기기
    // system("viva > NUL 2>&1");
    showFile(fp);   // 파일 내용 보여주기
    editFile(fp, newCheck);   // 파일 내용 편집하기

    fclose(fp);
    return 0;
}

void clearTerminal() {
    #ifdef _WIN32
        system("cls");  // Windows
    #else
        system("clear");  // macOS 및 다른 유닉스 계열
    #endif
}

void showFile(FILE* fp) {
    char buffer[BUFFER_SIZE];
    while(fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
}

void editFile(FILE *fp, int newCheck) {
    char buffer[BUFFER_SIZE] = {0}; // 버퍼 초기화
    int ch;
    int buffer_index = 0;

    #ifdef _WIN32
    #else
        initscr();            // ncurses 초기화
        cbreak();             // 캐릭터 모드로 전환
        noecho();             // 입력한 내용 숨기기
        keypad(stdscr, TRUE); // 특수 키 입력 활성화
    #endif

    while (1) {
        ch = getch();  // 키 입력 대기
        if(ch == 10) {  // Enter
            printf("\n");
        }
        else if (ch == 19) {  // Ctrl-S
            saveFile(fp, buffer, newCheck); // 실제 파일 저장 함수
            printf("파일이 저장되었습니다.\n");
        } 
        else if (ch == 17) {  // Ctrl-Q
            // clearTerminal()();
            break;  // 반복문 탈출하여 프로그램 종료
        }
        else if (ch == 6) {  // Ctrl-F
            printf("찾기 기능은 구현되지 않았습니다.\n");
        } 
        else {
            #ifdef _WIN32
                putchar(ch);  // 입력된 문자를 콘솔에 출력
                if (buffer_index < BUFFER_SIZE - 1) { // 버퍼 오버플로우 방지
                    buffer[buffer_index++] = ch;
                    buffer[buffer_index] = '\0'; // 문자열 종료
                }
            #else
                refresh();
                endwin();
            #endif
            
        }
    }
}

void saveFile(FILE *fp, char buffer[], int newCheck) {
    char newFileName[20];
    fprintf(fp, "%s", buffer);

    // 새 파일이면 파일명 입력받기
    if(newCheck == 1) {
        printf("\nPlease enter the file name : ");
        fgets(newFileName, sizeof(newFileName), stdin);
        size_t len = strlen(newFileName);
        if(len > 0 && newFileName[len - 1] == '\n')     // fgets는 줄바꿈 문자까지 입력받으므로 제거하기
            newFileName[len - 1] = '\0';
        fclose(fp);
        rename("No Name.c", newFileName);
        fopen(newFileName, "r+");
    } 
}

void quitFile(FILE *fp) {
    fclose(fp);
}

void find(FILE *fp) {

}
