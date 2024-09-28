#include <stdio.h>
#include <stdlib.h>

void clear_console() {
    // 시스템에 따라 콘솔 창을 지우는 명령어가 다를 수 있습니다.
    // Windows에서는 "cls", Unix/Linux/MacOS에서는 "clear"를 사용합니다.
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void print_fixed_message() {
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n"); // 여러 줄 띄우기
    printf("=== 고정된 메시지 ===\n");
}

int main() {
    char input[100];

    while (1) {
        clear_console();  // 콘솔을 지웁니다.
        print_fixed_message();  // 고정된 메시지를 출력합니다.
        
        printf("입력하세요: ");
        fgets(input, sizeof(input), stdin);

        if (input[0] == 'q') {  // 'q'를 입력하면 프로그램 종료
            break;
        }
        
        // 사용자 입력을 처리하는 로직 추가
    }

    return 0;
}