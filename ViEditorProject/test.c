#include <stdio.h>
#include <stdlib.h>

void saveToFile(const char *filename, const char *text) {
    // 파일을 쓰기 모드로 열기 (쓰기 모드: "w")
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("파일을 열 수 없습니다.\n");
        exit(1); // 파일 열기에 실패하면 프로그램 종료
    }

    // 텍스트를 파일에 쓰기
    fprintf(file, "%s", text);

    // 파일 닫기
    fclose(file);
    printf("파일이 성공적으로 저장되었습니다: %s\n", filename);
}

int main() {
    char text[1024]; // 사용자 입력을 받을 버퍼
    char filename[100];

    printf("저장할 파일 이름을 입력하세요: ");
    scanf("%s", filename);

    printf("저장할 텍스트를 입력하세요 (엔터 키로 종료):\n");
    scanf(" %[^\n]", text); // 엔터를 만나기 전까지의 텍스트를 입력받기

    // 파일 저장 함수 호출
    saveToFile(filename, text);

    return 0;
}
