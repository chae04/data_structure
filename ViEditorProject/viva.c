#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#define BUFFER_SIZE 1024

// 창 지우기
void clear() {
    #ifdef _WIN32
        system("cls");  // Windows
    #else
        system("clear");  // macOS 및 다른 유닉스 계열
    #endif
}

void save_file(FILE *file, const char *buffer) {
    fputs(buffer, file);
    fflush(file);
    printf("파일이 저장되었습니다.\n");
}

void display_text(FILE *file) {
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
}

void edit_text(FILE *file) {
    char buffer[BUFFER_SIZE];
    int ch;
    
    printf("\nHELP: Ctrl-S = save | Ctrl-Q = quit | Ctrl-F = find\n");

    while (1) {
        ch = getch();  // 키 입력 대기
        
        if (ch == 19) {  // Ctrl-S (ASCII 19)
            save_file(file, buffer);
        } 
        else if (ch == 17) {  // Ctrl-Q (ASCII 17)
            clear();
            break;  // 반복문 탈출하여 프로그램 종료
        }
        else if (ch == 6) {  // Ctrl-F (ASCII 6)
            printf("찾기 기능은 구현되지 않았습니다.\n");
        } 
        else {
            putchar(ch);  // 입력된 문자를 콘솔에 출력
            strncat(buffer, (char *)&ch, 1);  // 입력된 문자를 버퍼에 추가
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    file = fopen(filename, "r+");
    clear();
    system("./viva > /dev/null 2>&1");      // 파일을 열고 편집하는 동안, 프롬프트 숨기기

    if (file == NULL) {
        // File does not exist, create it
        file = fopen(filename, "w+");
        if (file == NULL) {
            perror("Error opening file");
            return 1;
        }
    }
    
    display_text(file);

    fseek(file, 0, SEEK_END); // Move the file pointer to the end
    edit_text(file);

    fclose(file);
    return 0;
}
