#include <stdio.h>
#include <stdlib.h>

#define MAX_PATIENTS 5

int patientQueue[MAX_PATIENTS];
int front = -1;
int rear = -1;

// Function to add a patient to the queue (Insert)
void insert(int patientID) {
    if (rear == MAX_PATIENTS - 1) {
        printf("Queue Overflow! The hospital queue is full. Cannot add patient ID %d.\n", patientID);
    } else {
        if (front == -1) {
            front = 0;
        }
        rear++;
        patientQueue[rear] = patientID;
        printf("Patient ID %d successfully added to the queue.\n", patientID);
    }
}

// Function to remove a patient after consultation (Delete)
void delete() {
    if (front == -1 || front > rear) {
        printf("Queue Underflow! No patients are currently waiting for consultation.\n");
    } else {
        printf("Patient ID %d has completed consultation and is successfully removed from the queue.\n", patientQueue[front]);
        front++;

        // Reset the queue pointers if all patients have been served
        if (front > rear) {
            front = -1;
            rear = -1;
        }
    }
}

// Function to display all waiting patients (Display)
void display() {
    if (front == -1 || front > rear) {
        printf("No patients are waiting in the queue.\n");
    } else {
        printf("Patients currently waiting in the queue (FIFO order): ");
        for (int i = front; i <= rear; i++) {
            printf("%d ", patientQueue[i]);
        }
        printf("\n");
    }
}

int main() {
    int choice, id;

    while (1) {
        printf("\n--- Hospital Patient Consultation Queue ---\n");
        printf("1. Add Patient (Insert)\n");
        printf("2. Call Next Patient (Delete)\n");
        printf("3. Display Waiting Patients (Display)\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Patient ID: ");
                scanf("%d", &id);
                insert(id);
                break;
            case 2:
                delete();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting system.\n");
                exit(0);
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    }

    return 0;
}
