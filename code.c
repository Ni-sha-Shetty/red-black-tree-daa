#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    char color; // R or B
    struct Node *left, *right, *parent;
} Node;

Node *root = NULL;

/* Create New Node */
Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));

    newNode->data = data;
    newNode->color = 'R'; // New node is RED
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->parent = NULL;

    return newNode;
}

/* Left Rotation */
void leftRotate(Node *x) {
    Node *y = x->right;

    x->right = y->left;

    if (y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

/* Right Rotation */
void rightRotate(Node *y) {
    Node *x = y->left;

    y->left = x->right;

    if (x->right != NULL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NULL)
        root = x;
    else if (y == y->parent->left)
        y->parent->left = x;
    else
        y->parent->right = x;

    x->right = y;
    y->parent = x;
}

/* Fix Red-Black Tree */
void fixInsert(Node *z) {

    while (z != root && z->parent->color == 'R') {

        Node *parent = z->parent;
        Node *grandparent = parent->parent;

        /* Parent is left child */
        if (parent == grandparent->left) {

            Node *uncle = grandparent->right;

            /* Case 1: Uncle is RED */
            if (uncle != NULL && uncle->color == 'R') {

                parent->color = 'B';
                uncle->color = 'B';
                grandparent->color = 'R';

                z = grandparent;
            }
            else {

                /* Case 2 */
                if (z == parent->right) {
                    z = parent;
                    leftRotate(z);
                }

                /* Case 3 */
                parent->color = 'B';
                grandparent->color = 'R';

                rightRotate(grandparent);
            }
        }

        /* Parent is right child */
        else {

            Node *uncle = grandparent->left;

            /* Case 1 */
            if (uncle != NULL && uncle->color == 'R') {

                parent->color = 'B';
                uncle->color = 'B';
                grandparent->color = 'R';

                z = grandparent;
            }
            else {

                /* Case 2 */
                if (z == parent->left) {
                    z = parent;
                    rightRotate(z);
                }

                /* Case 3 */
                parent->color = 'B';
                grandparent->color = 'R';

                leftRotate(grandparent);
            }
        }
    }

    root->color = 'B';
}

/* Insert Node */
void insert(int data) {

    Node *newNode = createNode(data);

    Node *y = NULL;
    Node *x = root;

    while (x != NULL) {

        y = x;

        if (newNode->data < x->data)
            x = x->left;
        else
            x = x->right;
    }

    newNode->parent = y;

    if (y == NULL)
        root = newNode;
    else if (newNode->data < y->data)
        y->left = newNode;
    else
        y->right = newNode;

    fixInsert(newNode);
}

/* Inorder Traversal */
void inorder(Node *root) {

    if (root != NULL) {

        inorder(root->left);

        printf("%d(%c) ", root->data, root->color);

        inorder(root->right);
    }
}

/* Main Function */
int main() {

    int n, value;

    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    printf("Enter %d node values:\n", n);

    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        insert(value);
    }

    printf("\nRed Black Tree (Inorder Traversal):\n");
    inorder(root);

    printf("\n");

    return 0;
}