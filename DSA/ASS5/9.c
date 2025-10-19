#include <stdio.h>
#include <stdlib.h>

typedef struct AVLNode {
    int data;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
} AVLNode;

int height(AVLNode* n) { return n ? n->height : 0; }
int max(int a, int b) { return (a > b) ? a : b; }

AVLNode* createNode(int data) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    node->data = data;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

AVLNode* rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

AVLNode* leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

int getBalance(AVLNode* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

AVLNode* insert(AVLNode* node, int key) {
    if (node == NULL)
        return createNode(key);
    // For BST
    if (key < node->data)
        node->left = insert(node->left, key);
    else if (key > node->data)
        node->right = insert(node->right, key);
    else
        return node;

    // For AVL
    // BCZ getBalance uses height , So I have to update height
    node->height = 1 + max(height(node->left), height(node->right));// IT's for left node
    int balance = getBalance(node);
    // L-L insertion
    if (balance > 1 && key < node->left->data)//key < node->left->data it's due to left becomes more when we put less no in left subtree
        return rightRotate(node);
    // R-R insertion
    if (balance < -1 && key > node->right->data)
        return leftRotate(node);
    // Left-right insetrion
    // When inserting element is greater than key 
    if (balance > 1 && key > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    // Right-Left insertion
    if (balance < -1 && key < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

// Get node with minimum value
AVLNode* minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

// Delete a node
AVLNode* deleteNode(AVLNode* root, int key) {
    if (root == NULL)
        return root;

    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
        // we get the key
    else {

        // CASE 1 & 2: Node has one child or no child
        if (root->left == NULL || root->right == NULL) {
            AVLNode* child = (root->left) ? root->left : root->right;

            // No child (leaf)
            if (child == NULL) {
                free(root);
                root = NULL;
            }
            // One child
            else {
                AVLNode* temp = root;
                root = child;   // Replace current node with its child
                free(temp);
            }
        }

        // CASE 3: Node has two children
        else {
            AVLNode* temp = minValueNode(root->right); // Find inorder successor
            root->data = temp->data;                   // Copy successor’s value
            root->right = deleteNode(root->right, temp->data); // Delete successor
        }
    }

    if (root == NULL)
        return root;

    // Update height
    root->height = 1 + max(height(root->left), height(root->right));
    int balance = getBalance(root);

    // Balance tree
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void preorder(AVLNode* root) {
    if (!root)
        return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 0;
    }

    FILE* fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error opening file.\n");
        return 0;
    }

    AVLNode* root = NULL;
    int val;
    while (fscanf(fp, "%d", &val) == 1) {
        root = insert(root, val);
    }
    fclose(fp);

    printf("Preorder traversal before deletion:\n");
    preorder(root);
    printf("\n");

    int delVal;
    printf("Enter value to delete: ");
    scanf("%d", &delVal);

    root = deleteNode(root, delVal);

    printf("Preorder traversal after deletion:\n");
    preorder(root);
    printf("\n");

    return 0;
}
