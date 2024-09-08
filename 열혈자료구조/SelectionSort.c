#include <stdio.h>

void SelSort(int arr[], int n) {
    int i, j;
    int maxIdx;
    int temp;

    for(i=0; i<n-1; i++) {
        maxIdx = i;

        // 최솟값 탐색
        for(j=i+1; j<n; j++) {      
            if(arr[j] < arr[maxIdx])        // 선택 정렬의 비교연산
                maxIdx = j;
        }

        // 교솬
        temp = arr[i];
        arr[i] = arr[maxIdx];
        arr[maxIdx] = temp;
    }
}

int main() {
    int arr[4] = {3,4,2,1};
    int i;

    SelSort(arr, sizeof(arr)/sizeof(int));

    for(i=0; i<4; i++)
        printf("%d ", arr[i]);
    
    printf("\n");
    return 0;
}