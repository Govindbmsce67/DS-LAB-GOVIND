#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void insertFront(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        printf("Inserted %d at the front.\n", data);
        return;
    }
    newNode->next = *head;
    (*head)->prev = newNode;
    *head = newNode;
    printf("Inserted %d at the front.\n", data);
}

void insertEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        printf("Inserted %d at the end.\n", data);
        return;
    }
    struct Node* tail = *head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = newNode;
    newNode->prev = tail;
    printf("Inserted %d at the end.\n", data);
}

void insertLeft(struct Node** head, int target, int newData) {
    if (*head == NULL) {
        printf("List is empty. Cannot find target %d.\n", target);
        return;
    }

    struct Node* curr = *head;

    while (curr != NULL && curr->data != target) {
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Node with value %d not found.\n", target);
        return;
    }

    struct Node* newNode = createNode(newData);
    newNode->next = curr;
    newNode->prev = curr->prev;

    if (curr->prev != NULL) {
        curr->prev->next = newNode;
    } else {
        *head = newNode;
    }
    curr->prev = newNode;

    printf("Inserted %d to the left of %d.\n", newData, target);
}

void deleteByValue(struct Node** head, int target) {
    if (*head == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    struct Node* curr = *head;

    while (curr != NULL && curr->data != target) {
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Node with value %d not found.\n", target);
        return;
    }

    if (curr == *head) {
        *head = curr->next;
    }

    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    }

    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    }

    free(curr);
    printf("Deleted node with value %d.\n", target);
}

void displayList(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* curr = head;
    printf("Doubly Linked List: NULL <-> ");
    while (curr != NULL) {
        printf("%d <-> ", curr->data);
        curr = curr->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = NULL;
    int choice, data, target, newData;

    while (1) {
        printf("\n--- Doubly Linked List Operations ---\n");
        printf("1. Insert at front\n");
        printf("2. Insert at end\n");
        printf("3. Insert a new node to the left of a node\n");
        printf("4. Delete a node based on a specific value\n");
        printf("5. Display the contents of the list\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert at front: ");
                scanf("%d", &data);
                insertFront(&head, data);
                break;

            case 2:
                printf("Enter value to insert at end: ");
                scanf("%d", &data);
                insertEnd(&head, data);
                break;

            case 3:
                printf("Enter the target node value: ");
                scanf("%d", &target);
                printf("Enter the new value to insert: ");
                scanf("%d", &newData);
                insertLeft(&head, target, newData);
                break;

            case 4:
                printf("Enter the value to delete: ");
                scanf("%d", &target);
                deleteByValue(&head, target);
                break;

            case 5:
                displayList(head);
                break;

            case 6:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
