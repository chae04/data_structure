#include <stdio.h>
#include "Point.h"

void SetPointPos(Point* ppos, int xpos, int ypos) { 
    ppos->xpos = xpos;
    ppos->ypos = ypos;
}

void ShowPointPos(Point* ppos) {
    printf("[%d %d]\n", ppos->xpos, ppos->ypos);
}

int PointComp(Point* pos1, Point* pos2) {
    if (pos1->xpos == pos2->xpos && pos1->ypos == pos2->ypos)   // 모두 같으면 0
        return 0;
    else if(pos1->xpos == pos2->xpos)                           // xpos만 같으면 1
        return 1;
    else if(pos1->ypos == pos2->ypos)                           // ypos만 같으면 2
        return 2;
    else                                                        // 모두 다르면 -1
        return -1;
}