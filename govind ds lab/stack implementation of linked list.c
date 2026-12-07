#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *top = NULL;

struct node *push(struct node *top, int value) {
    struct node *ptr = (struct node *)malloc(sizeof(struct node));
    if (ptr == NULL) {
        printf("\n MEMORY ALLOCATION FAILED");
        return top;
    }
    ptr->data = value;
    ptr->next = top; // Works whether top is NULL or not
    top = ptr;
    return top;
}

struct node *pop(struct node *top) {
    struct node *ptr = top;
    if (top == NULL) {
        printf("\n STACK UNDERFLOW");
    } else {
        top = top->next;
        printf("\n Popped value: %d", ptr->data);
        free(ptr);
    }
    return top;
}

int peek(struct node *top) {
    if (top == NULL) {
        return -1;
    }
    return top->data;
}

struct node *display(struct node *top) {
    struct node *ptr = top;
    if (top == NULL) {
        printf("\n STACK IS EMPTY");
    } else {
        printf("\n Stack elements:");
        while (ptr != NULL) {
            printf(" %d", ptr->data);
            ptr = ptr->next;
        }
    }
    return top;
}

int main() {
    int val, option;
    do {
        printf("\n\n *****MAIN MENU*****");
        printf("\n 1. PUSH\n 2. POP\n 3. PEEK\n 4. DISPLAY\n 5. EXIT");
        printf("\n Enter your option: ");
        if (scanf("%d", &option) != 1) break;

        switch (option) {
            case 1:
                printf("\n Enter the number to be pushed on stack: ");
                scanf("%d", &val);
                top = push(top, val);
                break;
            case 2:
                top = pop(top);
                break;
            case 3:
                val = peek(top);
                if (val != -1)
                    printf("\n The value at the top of stack is: %d", val);
                else
                    printf("\n STACK IS EMPTY");
                break;
            case 4:
                top = display(top);
                break;
            case 5:
                printf("\n Exiting...");
                break;
            default:
                printf("\n Invalid option!");
        }
    } while (option != 5);

    return 0;
}
