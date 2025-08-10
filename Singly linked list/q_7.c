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

int removeLoop(struct Node* head) {
    struct Node* slow = head;
    struct Node* fast = head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            struct Node* start = head;

            if (slow == head) {
                while (fast->next != slow)
                    fast = fast->next;
                fast->next = NULL;
                return 1;
            }

            while (start->next != slow->next) {
                start = start->next;
                slow = slow->next;
            }

            slow->next = NULL;
            return 1;
        }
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
    head->next = createNode(2);
    head->next->next = createNode(3);
    head->next->next->next = createNode(4);

    int pos = 1; 
    createLoop(head, pos);

    if (removeLoop(head))
        printf("true\n");
    else
        printf("false\n");

    return 0;
}
