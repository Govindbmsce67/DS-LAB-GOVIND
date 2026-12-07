#include <stdio.h>
#include <stdlib.h>

struct node {
    int coeff;
    int exp;
    struct node *next;
};

struct node *insert(struct node *head, int c, int e) {
    struct node *ptr = (struct node *)malloc(sizeof(struct node));
    struct node *temp;
    ptr->coeff = c;
    ptr->exp = e;
    ptr->next = NULL;

    if (head == NULL || e > head->exp) {
        ptr->next = head;
        head = ptr;
    } else {
        temp = head;
        while (temp->next != NULL && temp->next->exp >= e) {
            temp = temp->next;
        }
        if (temp->exp == e) {
            temp->coeff += c;
            free(ptr);
        } else {
            ptr->next = temp->next;
            temp->next = ptr;
        }
    }
    return head;
}

struct node *create(struct node *head) {
    int n, i, c, e;
    printf("Enter the number of terms: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter coefficient and exponent for term %d: ", i + 1);
        scanf("%d %d", &c, &e);
        head = insert(head, c, e);
    }
    return head;
}

struct node *add(struct node *p1, struct node *p2) {
    struct node *res = NULL;
    while (p1 != NULL && p2 != NULL) {
        if (p1->exp == p2->exp) {
            if (p1->coeff + p2->coeff != 0) {
                res = insert(res, p1->coeff + p2->coeff, p1->exp);
            }
            p1 = p1->next;
            p2 = p2->next;
        } else if (p1->exp > p2->exp) {
            res = insert(res, p1->coeff, p1->exp);
            p1 = p1->next;
        } else {
            res = insert(res, p2->coeff, p2->exp);
            p2 = p2->next;
        }
    }
    while (p1 != NULL) {
        res = insert(res, p1->coeff, p1->exp);
        p1 = p1->next;
    }
    while (p2 != NULL) {
        res = insert(res, p2->coeff, p2->exp);
        p2 = p2->next;
    }
    return res;
}

void display(struct node *head) {
    if (head == NULL) {
        printf("0\n");
        return;
    }
    while (head != NULL) {
        printf("%dx^%d", head->coeff, head->exp);
        head = head->next;
        if (head != NULL && head->coeff >= 0) {
            printf(" + ");
        } else if (head != NULL) {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    struct node *poly1 = NULL, *poly2 = NULL, *sum = NULL;

    printf("--- Enter First Polynomial ---\n");
    poly1 = create(poly1);

    printf("\n--- Enter Second Polynomial ---\n");
    poly2 = create(poly2);

    sum = add(poly1, poly2);

    printf("\nFirst Polynomial:  ");
    display(poly1);
    printf("Second Polynomial: ");
    display(poly2);
    printf("Resultant Sum:     ");
    display(sum);

    return 0;
}

