#include "list.h"
#include <stdlib.h>

void AddToHead1(struct Point *list, int x, int y){
    struct Point **PtrIx = (struct Point*)malloc(sizeof(struct Point));
    if (PtrIx) {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = NULL;
        if (list == NULL) {
            list = PtrIx;
        } else {
            PtrIx->next = list;
            list = PtrIx;
        }
    }
}
struct Point * AddToHead2(struct Point *list, int x, int y) {
    struct Point *PtrIx = (struct Point)malloc(sizeof(struct Point));
    if (PtrIx) {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = NULL;
        if (list == NULL) {
            list = PtrIx;
        } else {
            PtrIx->next = list;
            list = PtrIx;
        }
        return PtrIx;
    }
    return NULL;
}
