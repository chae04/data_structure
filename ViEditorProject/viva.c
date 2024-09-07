#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// 창 지우기
void clear() {
    #ifdef _WIN32
        system("cls");  // Windows
    #else
        system("clear");  // macOS 및 다른 유닉스 계열
    #endif
}

void display_text(FILE *file) {
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }  
}

void edit_text(FILE *file) {
    char buffer[BUFFER_SIZE];
    printf("Enter text (type 'END' on a new line to finish):\n");
    
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "END\n") == 0) {
            clear();
            break;
        }
        fputs(buffer, file);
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
    
    printf("Current content of %s:\n", filename);
    display_text(file);
    
    printf("\nEnter new content:\n");
    fseek(file, 0, SEEK_END); // Move the file pointer to the end
    edit_text(file);

    fclose(file);
    return 0;
}
