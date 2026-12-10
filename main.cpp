#include <QCoreApplication>

struct Persona {
    char name[100];
    char surname[100];
    size_t age;
    size_t id;
};

struct Drob {
    int chislitel;
    int znamenatel;
};
struct Point {
    int x;
    int y;
    Point *next;
};

struct Node {
    int value;
    Node* next;
};
void InsertionSort(struct Node **head);
void pushback(struct Node **head, int value);
void printlistandclean(struct Node **head);

void pushback(struct Node **head, int value) {
    struct Node *new_node = (Node*)malloc(sizeof(struct Node));

    printf("Current value to add to back of list - %d\n", value);
    if (new_node != NULL) {
        new_node->value = value;
        new_node->next = NULL;
        if (*head == NULL) {
            *head = new_node;
        } else {
            struct Node *current = *head;
            while (current->next != NULL) {
                current = current->next;

            }
            current->next = new_node;
        }
    }
}
void printlistandclean(struct Node **head) {
    if (*head != NULL) {
        struct Node *current_node = *head;
        while (current_node) {
            printf("%d, ", current_node->value);
            struct Node *next_node = current_node->next;
            free(current_node);
            current_node = next_node;
        }
        *head = NULL;
    }
}
void InsertionSort(struct Node **head) {
    printf("Sort is running... \n");
    if (*head != NULL) {
        struct Node *last_node = *head;
        while (last_node->next != NULL) {
            struct Node *current_node = last_node->next;
            if (current_node->value<last_node->value) {
                int find = 0;
                int last_value = 0;
                int value_to_insert = current_node->value;
                int current_value = 0;
                struct Node *current_place = *head;
                while (current_place!=current_node) {
                    if ((current_place->value > value_to_insert) && find == 0) {
                        last_value = current_place->value;
                        current_place->value = value_to_insert;
                        find = 1;
                    } else {
                        if (find) {
                            current_value = current_place->value;
                            current_place->value = last_value;
                            last_value = current_value;
                        }
                    }
                    current_place = current_place->next;
                }
                current_node->value = last_value;
            }
            last_node = last_node->next;

        }
    }

}

int main() {

    struct Drob d1 = {1, 2};
    struct Persona PrsA = {"Kirill", "Kornienko", 17, 123125151};
    struct Persona *PrsC = NULL;
    PrsC = (Persona*)malloc(sizeof(Persona));
    PrsC->age = 25;
    PrsC->id = 111111;

    int size_d1 = sizeof(d1);
    printf("Size of d1(drob struct) - %d \n", size_d1);
    strcpy(PrsC->surname, "Sergeev");
    strcpy(PrsA.name, "Ivan");
    PrsA.age = 29;
    printf("New info in PrsA: name - %s, surname - %s, age - %d, id - %d \n", PrsA.name, PrsA.surname,  PrsA.age, PrsA.id);
    printf("New info in PrsA: name - %s, surname - %s, age - %d, id - %d \n", PrsC->name, PrsC->surname,  PrsC->age, PrsC->id);

    free(PrsC);

    struct Point *head = NULL;
    struct Point *el_a = (struct Point*)malloc(sizeof(struct Point));
    head = el_a;
    el_a->x = 1;
    el_a->y = 2;
    el_a->next = NULL;

    struct Point *el_b = (struct Point*)malloc(sizeof(struct Point));
    el_b->x = 4;
    el_b->y = 5;
    el_b-> next = NULL;

    struct Point *el_c = (struct Point*)malloc(sizeof(struct Point));
    el_c->x = 3;
    el_c->y = 6;
    el_c-> next = NULL;
    el_a->next = el_b;
    el_b->next = el_c;

    struct Point *ptrIx = NULL;
    ptrIx = head;
    while (ptrIx) {
        printf("point(%d, %d)\n", ptrIx->x, ptrIx->y);
        ptrIx = ptrIx->next;
    }

    void AddToHead(struct Point *list, int x, int y);

    srand(time(NULL));
    int size, type;
    struct Node *head = NULL;

    printf("Input size and type of List \n");
    scanf("%d %d", &size, &type);

    for (int i=0; i<size; i++) {
        pushback(&head, rand()%10);
    }
    InsertionSort(&head);
    printlistandclean(&head);


    return 0;
}