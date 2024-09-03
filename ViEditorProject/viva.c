#include <stdio.h>


int main() {
    FILE *fp;
    int c;

    fp = fopen("test.txt", "w");

    if(fp == NULL){
        printf("파일열기 실패\n");
    } else {
        printf("파일열기 성공\n");
    } 
    
    fputc('a', fp);
    fputc('b', fp);
    fputc('x', fp);
    
    while((c = fgetc(fp)) != EOF){
        putchar(c);
    }

    fclose(fp);

    return 0;
}