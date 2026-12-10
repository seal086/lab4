#ifndef LIST_H
#define LIST_H

struct Point {
    int x;
    int y;
    struct Point *next;
};

void AddToHead1(struct Point *list, int x, int y);
struct Point * AddToHead2(struct Point *list, int x, int y);
bool AddToHead3(struct Point **list, int x, int y);
struct Point * AddToHead4(struct Point **list, int x, int y);

#endif // LIST_H
