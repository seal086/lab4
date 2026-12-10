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
int* CreateArrayOfTypeWithRange(size_t size, int RangeA, int RangeB, int type);
void pushback(struct Node **head, int value);
void buildListFromArray(Node** head, int *mas, int size);

#endif // LIST_H
