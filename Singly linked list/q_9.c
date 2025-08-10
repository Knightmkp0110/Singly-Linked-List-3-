#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

struct Node* reverse(struct Node* head) {
    struct Node* prev = NULL;
    struct Node* curr = head;
    struct Node* next;
    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

struct Node* addLists(struct Node* head1, struct Node* head2) {
    head1 = reverse(head1);
    head2 = reverse(head2);

    struct Node* result = NULL;
    struct Node* temp;
    int carry = 0, sum;

    while (head1 || head2 || carry) {
        int val1 = head1 ? head1->data : 0;
        int val2 = head2 ? head2->data : 0;

        sum = val1 + val2 + carry;
        carry = sum / 10;

        temp = newNode(sum % 10);
        temp->next = result;
        result = temp;

        if (head1) head1 = head1->next;
        if (head2) head2 = head2->next;
    }

    while (result && result->data == 0 && result->next)
        result = result->next;

    return result;
}

void printList(struct Node* head) {
    while (head) {
        printf("%d", head->data);
        if (head->next)
            printf(" ");
        head = head->next;
    }
    printf("\n");
}

void append(struct Node** headRef, int data) {
    struct Node* node = newNode(data);
    if (!*headRef) {
        *headRef = node;
        return;
    }
    struct Node* temp = *headRef;
    while (temp->next)
        temp = temp->next;
    temp->next = node;
}

int main() {
    struct Node* head1 = NULL;
    struct Node* head2 = NULL;

    append(&head1, 4);
    append(&head1, 5);

    append(&head2, 3);
    append(&head2, 4);
    append(&head2, 5);

    struct Node* result = addLists(head1, head2);
    printList(result);

    return 0;
}
