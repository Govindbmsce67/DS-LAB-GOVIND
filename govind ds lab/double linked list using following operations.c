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
    newnode->next = newnode;
    return newnode;
}

void insert_end(int val) {
    struct node *newnode = getnode(val);
    if (head == NULL) {
        head = newnode;
        return;
    }
    struct node *temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }
    temp->next = newnode;
    newnode->next = head;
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

void insert_pos(int val, int pos) {
    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }
    struct node *newnode = getnode(val);
    if (head == NULL) {
        if (pos == 1) {
            head = newnode;
        } else {
            printf("Position out of range\n");
            free(newnode);
        }
        return;
    }
    if (pos == 1) {
        struct node *tail = head;
        while (tail->next != head) {
            tail = tail->next;
        }
        newnode->next = head;
        tail->next = newnode;
        head = newnode;
        return;
    }
    struct node *temp = head;
    int i = 1;
    while (i < pos - 1 && temp->next != head) {
        temp = temp->next;
        i++;
    }
    if (i < pos - 1) {
        printf("Position out of range\n");
        free(newnode);
        return;
    }
    newnode->next = temp->next;
    temp->next = newnode;
}

void delete_val(int val) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct node *curr = head, *prev = NULL;
    if (head->data == val && head->next == head) {
        free(head);
        head = NULL;
        printf("Deleted %d\n", val);
        return;
    }
    if (head->data == val) {
        struct node *tail = head;
        while (tail->next != head) {
            tail = tail->next;
        }
        head = head->next;
        tail->next = head;
        free(curr);
        printf("Deleted %d\n", val);
        return;
    }
    prev = head;
    curr = head->next;
    while (curr != head && curr->data != val) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == head) {
        printf("Value not found\n");
        return;
    }
    prev->next = curr->next;
    free(curr);
    printf("Deleted %d\n", val);
}

void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct node *temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(head)\n");
}

int main() {
    int ch, val, pos;
    while (1) {
        printf("\n1.Create  2.Insert Pos  3.Delete Val  4.Display  5.Exit\n");
        printf("Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                create();
                break;
            case 2:
                printf("Enter value and position: ");
                scanf("%d %d", &val, &pos);
                insert_pos(val, pos);
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                delete_val(val);
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("Wrong choice\n");
        }
    }
    return 0;
}
