#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node in a doubly linked list
typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

// Function to create a new node
Node* createNode(int data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// Function to insert a node at the beginning of the list
void insertAtBeginning(Node** head, int data) {
    Node* newNode = createNode(data);
    if (newNode == NULL) return;

    newNode->next = *head; // Point newNode's next to current head

    if (*head != NULL) {
        (*head)->prev = newNode; // Set current head's prev to newNode
    }

    *head = newNode; // Update head to newNode
}

// Function to insert a node at a specific position in the list
void insertAtPosition(Node** head, int position, int data) {
    if (position < 1) {
        printf("Position should be greater than 0\n");
        return;
    }

    Node* newNode = createNode(data);
    if (newNode == NULL) return;

    if (position == 1) {
        newNode->next = *head;
        if (*head != NULL) {
            (*head)->prev = newNode;
        }
        *head = newNode;
        return;
    }

    Node* current = *head;
    int currentPosition = 1;

    // Traverse to the node just before the desired position
    while (current && currentPosition < position - 1) {
        current = current->next;
        currentPosition++;
    }

    if (current) {
        newNode->next = current->next; // Set newNode's next to current's next
        newNode->prev = current; // Set newNode's prev to current

        if (current->next) {
            current->next->prev = newNode; // Update the next node's prev to newNode
        }
        current->next = newNode; // Update current's next to newNode
    } else {
        printf("Position out of range\n");
        free(newNode);
    }
}

// Function to delete a node at a specific position in the list
void deleteAtPosition(Node** head, int position) {
    if (position < 1) {
        printf("Position should be greater than 0\n");
        return;
    }

    Node* current = *head;

    if (position == 1) {
        if (current) {
            *head = current->next; // Update head to the next node
            if (*head) {
                (*head)->prev = NULL; // Set new head's prev to NULL
            }
            free(current);
        } else {
            printf("Position out of range\n");
        }
        return;
    }

    int currentPosition = 1;

    // Traverse to the node at the desired position
    while (current && currentPosition < position) {
        current = current->next;
        currentPosition++;
    }

    if (current) {
        if (current->prev) {
            current->prev->next = current->next; // Update prev node's next
        }

        if (current->next) {
            current->next->prev = current->prev; // Update next node's prev
        }

        free(current);
    } else {
        printf("Position out of range\n");
    }
}

// Function to print the linked list in forward direction
void printList(Node* head) {
    Node* temp = head;
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Function to free the entire doubly linked list
void freeList(Node** head) {
    Node* current = *head;
    Node* nextNode;

    while (current) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }

    *head = NULL;
}

int main() {
    Node* head = NULL;

    // Create the linked list with values 1, 2, 3, 4, 5
    insertAtBeginning(&head, 1);
    insertAtBeginning(&head, 2);
    insertAtBeginning(&head, 3);
    insertAtBeginning(&head, 4);
    insertAtBeginning(&head, 5);

    printf("Doubly Linked list: ");
    printList(head);

    int choice;
    int data;
    int position;

    while (1) {
        printf("Enter your choice:\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at position\n");
        printf("3. Delete at position\n");
        printf("4. Print linked list\n");
        printf("5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data to insert at beginning: ");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                break;
            case 2:
                printf("Enter position to insert: ");
                scanf("%d", &position);
                printf("Enter data to insert: ");
                scanf("%d", &data);
                insertAtPosition(&head, position, data);
                break;
            case 3:
                printf("Enter position to delete: ");
                scanf("%d", &position);
                deleteAtPosition(&head, position);
                break;
            case 4:
                printf("Doubly Linked list: ");
                printList(head);
                break;
            case 5:
                freeList(&head); // Free the list before exiting
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}

