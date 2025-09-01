#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct Node {
    char value;
    struct Node *left, *right;
} Node;

// Stack structure
typedef struct Stack {
    Node *data[100];
    int top;
} Stack;

// Stack operations
void push(Stack *stack, Node *node) {
    stack->data[++stack->top] = node;
}

Node *pop(Stack *stack) {
    return stack->data[stack->top--];
}

// Utility functions
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Convert infix to postfix
void infixToPostfix(char *infix, char *postfix) {
    char stack[100];
    int top = -1, j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isdigit(c) || isalpha(c)) {
            postfix[j++] = c; // Add operands to postfix
        } else if (c == '(') {
            stack[++top] = c; // Push '(' to stack
        } else if (c == ')') {
            // Pop until '(' is found
            while (top != -1 && stack[top] != '(') {
                postfix[j++] = stack[top--];
            }
            top--; // Remove '('
        } else if (isOperator(c)) {
            // Pop higher or equal precedence operators
            while (top != -1 && precedence(stack[top]) >= precedence(c)) {
                postfix[j++] = stack[top--];
            }
            stack[++top] = c; // Push current operator
        }
    }

    // Pop remaining operators
    while (top != -1) {
        postfix[j++] = stack[top--];
    }

    postfix[j] = '\0'; // Null-terminate postfix expression
}

// Construct expression tree from postfix expression
Node *constructTree(char *postfix) {
    Stack stack;
    stack.top = -1;

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        Node *node = (Node *)malloc(sizeof(Node));
        node->value = c;
        node->left = node->right = NULL;

        if (isOperator(c)) {
            node->right = pop(&stack); // Right child
            node->left = pop(&stack);  // Left child
        }

        push(&stack, node);
    }

    return pop(&stack);
}

// Inorder traversal of the expression tree
void inorderTraversal(Node *root) {
    if (root) {
        inorderTraversal(root->left);
        printf("%c ", root->value);
        inorderTraversal(root->right);
    }
}

// Menu-driven program
int main() {
    char infix[100], postfix[100];
    Node *tree = NULL;

    while (1) {
        printf("\n--- Binary Expression Tree Menu ---\n");
        printf("1. Enter an expression\n");
        printf("2. Build Expression Tree\n");
        printf("3. Display Inorder Traversal\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter an infix expression: ");
                fgets(infix, sizeof(infix), stdin);
                infix[strcspn(infix, "\n")] = '\0'; // Remove trailing newline
                break;

            case 2:
                infixToPostfix(infix, postfix);
                tree = constructTree(postfix);
                printf("Expression tree built successfully!\n");
                break;

            case 3:
                if (tree) {
                    printf("Inorder Traversal of Expression Tree: ");
                    inorderTraversal(tree);
                    printf("\n");
                } else {
                    printf("Tree is not built yet. Please build the tree first.\n");
                }
                break;

            case 4:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
