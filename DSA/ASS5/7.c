#include <stdio.h>
#include<stdlib.h>
typedef struct BinaryTree{
    int data;
    struct BinaryTree* left;
    struct BinaryTree* right;
}TreeNode;
TreeNode *createNode(int val){
    TreeNode* new_node = (TreeNode*)malloc(sizeof(TreeNode));
    new_node->data = val;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}
TreeNode* insert(TreeNode*root,int val){
    if (!root)
    {
       return createNode(val);// If I got NULL, there I have to create
    }
    else
    {
        if (root->data > val)
        {
            root->left = insert(root->left,val);
        }
        if (root->data<val)
        {
            root->right = insert(root->right,val);
        } 
        
    }
    return root;

}
void preorder(TreeNode* root){
    if(!root) return;
    printf("%d ",root->data);
    preorder(root->left);
    preorder(root->right);
}
int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 0;
    }
    FILE *fp = fopen(argv[1],"r");
    if (!fp)
    {
        printf("File can't be open\n");
        return 0;
    }

    TreeNode* root = NULL;
    int val;
    while (fscanf(fp, "%d", &val) == 1) {
        root = insert(root,val);
    }
    fclose(fp);
    preorder(root);
    return 0;
}