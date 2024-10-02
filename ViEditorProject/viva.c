#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    system("./viva > /dev/null 2>&1");      // 파일을 열고 편집하는 동안, 터미널 출력 숨기기
    // system(".\\viva > NUL 2>&1");

    // 파일 열기 --------------------------------------------------
    if (argc == 1) {   // 파일명 지정하지 않고 실행하면, 새 파일 열기
        fp = fopen("No Name.c", "w+");
        newCheck = 1;
    }
    else if (argc == 2) {    // 파일명을 지정하고 실행하면, 해당 파일 열기
        fp = fopen(argv[1], "r+");
        if (fp == NULL)
            fp = fopen(argv[1], "w+");
    }
    else {
        printf("Command error\n");
        return 1;
    }

    if (fp == NULL) {    // 파일 열기 실패하면
        printf("Failed to open file\n");
        return 1;
    }

    showFile(fp);   // 파일 내용 보여주기
    editFile(fp, newCheck);   // 파일 내용 편집하기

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
    rewind(fp); // 파일 포인터를 파일의 시작으로 이동
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
    rewind(fp); // 이후의 작업을 위해 파일 포인터를 다시 파일의 시작으로 이동
}

void editFile(FILE* fp, int newCheck) {
    char buffer[BUFFER_SIZE] = { 0 }; // 버퍼 초기화
    int ch;
    int buffer_index = 0;

    while (1) {
        ch = getchar();  // 키 입력 대기
        if (ch == 10) {  // Enter
            buffer[buffer_index++] = '\n';
            printf("\n");
        }
        else if (ch == 19) {  // Ctrl-S
            saveFile(fp, buffer, newCheck); // 실제 파일 저장 함수
            buffer_index = 0; // 버퍼 인덱스를 초기화
            memset(buffer, 0, sizeof(buffer)); // 버퍼 초기화
            printf("파일이 저장되었습니다.\n");
        }
        else if (ch == 17) {  // Ctrl-Q
            break;  // 반복문 탈출하여 프로그램 종료
        }
        else if (ch == 6) {  // Ctrl-F
            printf("찾기 기능은 구현되지 않았습니다.\n");
        }
        else {
            buffer[buffer_index++] = (char)ch; // 버퍼에 문자 추가
            putchar(ch); // 입력된 문자를 출력
        }
    }
}

void saveFile(FILE* fp, char buffer[], int newCheck) {
    char newFileName[20];
    fseek(fp, 0, SEEK_END); // 파일 포인터를 파일 끝으로 이동
    fprintf(fp, "%s", buffer); // 버퍼 내용을 파일에 기록
    fflush(fp); // 파일을 디스크에 플러시

    // 새 파일이면 파일명 입력받기
    if (newCheck == 1) {
        printf("\nPlease enter the file name : ");
        fgets(newFileName, sizeof(newFileName), stdin);
        size_t len = strlen(newFileName);
        if (len > 0 && newFileName[len - 1] == '\n')     // fgets는 줄바꿈 문자까지 입력받으므로 제거하기
            newFileName[len - 1] = '\0';
        fclose(fp);
        rename("No Name.c", newFileName);
        fp = fopen(newFileName, "r+"); // 파일을 새 이름으로 다시 열기
    }
}

void quitFile(FILE* fp) {
    fclose(fp);
}

void find(FILE* fp) {

}
