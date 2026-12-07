#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *front = NULL;
struct node *rear = NULL;

void enqueue(int value) {
    struct node *ptr = (struct node *)malloc(sizeof(struct node));
    if (ptr == NULL) {
        printf("\n OVERFLOW");
        return;
    }
    ptr->data = value;
    ptr->next = NULL;
    if (front == NULL) {
        front = rear = ptr;
    } else {
        rear->next = ptr;
        rear = ptr;
    }
}

void dequeue() {
    struct node *ptr;
    if (front == NULL) {
        printf("\n UNDERFLOW");
        return;
    }
    ptr = front;
    printf("\n Deleted element: %d", ptr->data);
    front = front->next;
    if (front == NULL) {
        rear = NULL;
    }
    free(ptr);
}

int peek() {
    if (front == NULL) {
        return -1;
    }
    return front->data;
}

void display() {
    struct node *ptr = front;
    if (front == NULL) {
        printf("\n QUEUE IS EMPTY");
    } else {
        printf("\n Queue elements:");
        while (ptr != NULL) {
            printf(" %d", ptr->data);
            ptr = ptr->next;
        }
    }
}

int main() {
    int val, option;
    do {
        printf("\n\n *****MAIN MENU*****");
        printf("\n 1. INSERT\n 2. DELETE\n 3. PEEK\n 4. DISPLAY\n 5. EXIT");
        printf("\n Enter your option: ");
        if (scanf("%d", &option) != 1) break;

        switch (option) {
            case 1:
                printf("\n Enter the number to insert in the queue: ");
                scanf("%d", &val);
                enqueue(val);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                val = peek();
                if (val != -1)
                    printf("\n The value at front of queue is: %d", val);
                else
                    printf("\n QUEUE IS EMPTY");
                break;
            case 4:
                display();
                break;
            case 5:
                break;
            default:
                printf("\n Invalid option!");
        }
    } while (option != 5);

    return 0;
}
