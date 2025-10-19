#include <stdio.h>
#include <stdlib.h>

typedef struct BinaryTree {
    int data;
    struct BinaryTree* left;
    struct BinaryTree* right;
} TreeNode;

// Create a new node
TreeNode* createNode(int val) {
    TreeNode* new_node = (TreeNode*)malloc(sizeof(TreeNode));
    new_node->data = val;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Insert node into BST
TreeNode* insert(TreeNode* root, int val) {
    if (!root)
        return createNode(val);

    if (val < root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);
    
    return root;
}

// Reverse inorder traversal (Right → Root → Left)
void printDescending(TreeNode* root) {
    if (!root) return;
    printDescending(root->right);
    printf("%d ", root->data);
    printDescending(root->left);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 0;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("File can't be opened\n");
        return 0;
    }

    TreeNode* root = NULL;
    int val;
    while (fscanf(fp, "%d", &val) == 1) {
        root = insert(root, val);
    }
    fclose(fp);

    printf("Nodes of BST in descending order:\n");
    printDescending(root);
    printf("\n");

    return 0;
}
