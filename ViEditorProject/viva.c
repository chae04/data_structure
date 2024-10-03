#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

/* ----------------------- FUNCTION ----------------------- */

void showFile(FILE* fp);
void editFile(FILE* fp);
void clearTerminal();

/* -------------------------------------------------------- */

int main(int argc, char* argv[]) {
    FILE* fp = NULL;
    int newFileCheck = 0;

    /* ----------------------- OPEN FILE ----------------------- */
    // 파일명 지정 X, 새 파일 생성 및 열기
    if(argc == 1) {
        fp = fopen("NewFile.c", "w+");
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
    showFile(fp);

    /* ----------------------- EDIT FILE ----------------------- */
    editFile(fp);
    clearTerminal();






    fclose(fp);
    return 0;
}




// 실행 후 커서는 파일 끝에 위치
void showFile(FILE* fp) {
    char buffer[BUFFER_SIZE] = {0};
    rewind(fp);
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
}

void editFile(FILE* fp) {
    char buffer[BUFFER_SIZE] = {0};
    int ch;

    while(1) {
        ch = getchar();
        if(ch == 24) {      // 일단 임의로 ctrl+x
            printf("종료되었습니다.\n");
            break;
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