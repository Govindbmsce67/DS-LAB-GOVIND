#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL;

struct node* getnode(int val) {
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = val;
    newnode->next = NULL;
    return newnode;
}

void insert_beg(int val) {
    struct node *newnode = getnode(val);
    newnode->next = head;
    head = newnode;
}

void insert_end(int val) {
    struct node *newnode = getnode(val);
    if (head == NULL) {
        head = newnode;
        return;
    }
    struct node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newnode;
}

void insert_pos(int val, int pos) {
    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }
    if (pos == 1) {
        insert_beg(val);
        return;
    }
    struct node *temp = head;
    int i = 1;
    while (i < pos - 1 && temp != NULL) {
        temp = temp->next;
        i++;
    }
    if (temp == NULL) {
        printf("Position out of range\n");
        return;
    }
    struct node *newnode = getnode(val);
    newnode->next = temp->next;
    temp->next = newnode;
}

void create() {
    int n, val, i;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &val);
        insert_end(val);
    }
}

void display() {
    struct node *temp = head;
    if (temp == NULL) {
        printf("List is empty\n");
        return;
    }
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int ch, val, pos;
    while (1) {
        printf("\n1.Create  2.Insert Beg  3.Insert Pos  4.Insert End  5.Display  6.Exit\n");
        printf("Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                create();
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insert_beg(val);
                break;
            case 3:
                printf("Enter value and position: ");
                scanf("%d %d", &val, &pos);
                insert_pos(val, pos);
                break;
            case 4:
                printf("Enter value: ");
                scanf("%d", &val);
                insert_end(val);
                break;
            case 5:
                display();
                break;
            case 6:
                exit(0);
            default:
                printf("Wrong choice\n");
        }
    }
    return 0;
}
