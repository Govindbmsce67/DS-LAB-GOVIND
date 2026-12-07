#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 5

int cqueue[MAX_SIZE];
int front = -1;
int rear = -1;

void insert(int value) {
    if ((front == 0 && rear == MAX_SIZE - 1) || (rear + 1) % MAX_SIZE == front) {
        printf("Queue Overflow! Circular queue is full.\n");
    } else {
        if (front == -1) {
            front = 0;
        }
        rear = (rear + 1) % MAX_SIZE;
        cqueue[rear] = value;
        printf("Inserted %d into circular queue.\n", value);
    }
}

void delete() {
    if (front == -1) {
        printf("Queue Empty! Underflow condition.\n");
    } else {
        printf("Deleted %d from circular queue.\n", cqueue[front]);
        if (front == rear) {
            // Queue has only one element, reset after deletion
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % MAX_SIZE;
        }
    }
}

void display() {
    if (front == -1) {
        printf("Circular Queue is Empty!\n");
    } else {
        printf("Circular Queue elements: ");
        int i = front;
        while (1) {
            printf("%d ", cqueue[i]);
            if (i == rear)
                break;
            i = (i + 1) % MAX_SIZE;
        }
        printf("\n");
    }
}

int main() {
    int choice, value;
    do {
        printf("\n--- Circular Queue Menu ---\n");
        printf("1. Insert\n2. Delete\n3. Display\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter integer to insert: ");
                scanf("%d", &value);
                insert(value);
                break;
            case 2:
                delete();
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (1);

    return 0;
}
