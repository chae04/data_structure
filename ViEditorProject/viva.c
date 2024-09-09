#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// 함수 ----------------------------------------------------------
void clear();                   // 창 지우기
void showFile(FILE* fp);        // 파일 내용 보기
void addToFile(FILE* fp);       // 파일에 내용 추가하기
void editFile(FILE* fp);        // 파일 편집하기
void saveFile(FILE* fp);        // 파일 저장하기
void quitFile(FILE* fp);        // 종료하기
void find(FILE* fp);            // 탐색하기
// --------------------------------------------------------------

int main(int argc, char* argv[]) {
    FILE* fp = NULL;
    int ch;

    // 파일 열기 --------------------------------------------------
    if(argc == 1)   // 파일명 지정하지 않고 실행하면, 새 파일 열기
        fp = fopen("New File.c", "w+");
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
    
    showFile(fp);   // 파일 내용 보여주기
    editFile(fp);   // 파일 내용 편집하기


    fclose(fp);
    return 0;
}

void clear() {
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

void addToFile(FILE *fp) {
    char input[BUFFER_SIZE];
    
}

void editFile(FILE *fp) {
   char buffer[BUFFER_SIZE];
    int ch;
    
    printf("\nHELP: Ctrl-S = save | Ctrl-Q = quit | Ctrl-F = find\n");

    while (1) {
        ch = getchar();  // 키 입력 대기
        
        if (ch == 19) {  // Ctrl-S (ASCII 19)
            printf("파일이 저장되었습니다.\n");
            // save_file(fp, buffer);
        } 
        else if (ch == 17) {  // Ctrl-Q (ASCII 17)
            clear();
            break;  // 반복문 탈출하여 프로그램 종료
        }
        else if (ch == 6) {  // Ctrl-F (ASCII 6)
            printf("찾기 기능은 구현되지 않았습니다.\n");
        } 
        else {
            // putchar(ch);  // 입력된 문자를 콘솔에 출력
            strncat(buffer, (char *)&ch, 1);  // 입력된 문자를 버퍼에 추가ㄴ
        }
    }

}

void saveFile(FILE *fp) {

}

void quitFile(FILE *fp) {

}

void find(FILE *fp) {

}
