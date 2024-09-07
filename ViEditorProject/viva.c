#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// 함수 ----------------------------------------------------------
void clear();   // 창 지우기
void showFile(FILE* fp);    // 파일 내용 보기
// --------------------------------------------------------------

int main(int argc, char* argv[]) {
    FILE* fp = NULL;

    if(argc == 1)   // 파일명 지정하지 않고 실행하면, 새 파일 열기
        fp = fopen("New File.c", "w");
    else if(argc == 2)    // 파일명을 지정하고 실행하면, 해당 파일 열기
        fp = fopen(argv[1], "a");
    else {
        printf("Command error\n");
        return 1;
    }

    if(fp == NULL) {    // 파일 열기 실패하면
        printf("Failed to open file\n");
        return 1;
    }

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


}