#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

int hasLoop(struct Node* head) {
    struct Node* slow = head;
    struct Node* fast = head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
            return 1;
    }
    return 0;
}

void createLoop(struct Node* head, int pos) {
    if (pos == 0)
        return;

    struct Node* loopNode = NULL;
    struct Node* current = head;
    int count = 1;

    while (current->next != NULL) {
        if (count == pos)
            loopNode = current;
        current = current->next;
        count++;
    }

    current->next = loopNode;
}

int main() {
    struct Node* head = createNode(1);
    head->next = createNode(3);
    head->next->next = createNode(4);

    int pos = 2; 
    createLoop(head, pos);

    if (hasLoop(head))
        printf("true\n");
    else
        printf("false\n");

    return 0;
}
