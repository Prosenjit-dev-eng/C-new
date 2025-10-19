#include <stdio.h>
typedef struct Node
{
    int data;
    struct Node* left;
    struct Node* right;
}Node;
Node* newNode(int data)
{
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}
Node* solve(int inorder[], int preorder[], int inorderStart, int inorderEnd, int* preorderIndex)
{
    if (inorderStart > inorderEnd)
        return NULL;
    int curr = preorder[*preorderIndex];
    (*preorderIndex)++;
    Node* node = newNode(curr);
    int k = -1;
    for (int i = inorderStart; i <= inorderEnd; i++)
    {
        if (inorder[i] == curr)
        {
            k = i;
            break;
        }
    }
    node->left = solve(inorder, preorder, inorderStart, k - 1, preorderIndex);
    node->right = solve(inorder, preorder, k + 1, inorderEnd, preorderIndex);
    return node;
}
Node* buildTree(int inorder[], int preorder[], int n)
{
    int preorderIndex = 0;
    Node* ans = solve(inorder, preorder, 0, n - 1, &preorderIndex);
    return ans;// We als return root bcz by root we can find the tree
}
int main()
{
    
    return 0;
}