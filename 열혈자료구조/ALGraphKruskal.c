#include <stdio.h>
#include "ALGraphKruskal.h"

void GraphInit(ALGraph* pg, int nv) {
    
}

// 이전 함수와 동일함
void GraphDestroy(ALGraph* pg);

// 이전 함수의 선언 및 정의와 차이가 있음
void AddEdge(ALGraph* pg, int fromV, int toV, int weight);

// 이전 함수와 동일함
void ShowGraphEdgeInfo(ALGraph* pg);

// 이전 함수와 동일함
void DFShowGraphVertex(ALGraph* pg, int startV);

// 새로 추가된 함수
void ConKruskalMST(ALGraph* pg);        // 최소 비용 신장 트리의 구성

// 새로 추가된 함수
void ShowGraphEdgeWeightInfo(ALGraph* pg);      // 가중치 정보 출력