#include <stdio.h>

int Fibo(int n) {       // 피보나치 수열의 n번째 값 반환
    if (n == 1) {       // 피보나치 수열의 첫 번째 값을 요구하면,
        return 0;
    }
    else if (n == 2) {  // 피보나치 수열의 두 번째 값을 요구하면,
        return 1;
    }
    else {              // 피보나치 수열의 세 번째 이후의 값을 요구하면,
        return Fibo(n-1) + Fibo(n-2);
    }
}

int main() {
    int n;
    for(n=1; n<15; n++) {       // 수열의 1번째 값부터 14번째 값까지
        printf("%d ", Fibo(n));
    }
    return 0;
}