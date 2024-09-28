#include <stdio.h>
#include <unistd.h>

void setCursorPosition(int x, int y) {
    printf("\033[%d;%dH", y, x); // ANSI 이스케이프 코드로 커서 위치 설정
}

int main() {
    // 화면 크기 설정 (가로 80, 세로 24)
    printf("\033[8;24;80t"); // 터미널 크기 조정 (옵션)

    // 당신의 메시지를 출력합니다.
    const char *message = "이곳에 고정할 메시지입니다.";

    // 커서를 맨 아래로 이동합니다.
    setCursorPosition(1, 24); // 1은 x좌표, 24는 y좌표 (1부터 시작)

    // 메시지를 출력합니다.
    printf("%s\n", message);

    // 프로그램이 종료되지 않도록 대기합니다.
    getchar();

    return 0;
}
