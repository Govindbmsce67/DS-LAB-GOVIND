#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

int main() {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    newNode->data = 50;
    newNode->next = NULL;

    printf("Node Data: %d\n", newNode->data);
    printf("Node Next: %p\n", (void*)newNode->next);

    free(newNode);

    return 0;
}
