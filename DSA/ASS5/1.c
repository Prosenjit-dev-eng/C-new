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
void preorder(TreeNode* root){
    if(!root) return;
    printf("%d ",root->data);
    preorder(root->left);
    preorder(root->right);
}
void inorder(TreeNode* root){
    if(!root) return;
    inorder(root->left);
    printf("%d ",root->data);
    inorder(root->right);
}
void postorder(TreeNode* root){
    if(!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ",root->data);
}
// Queue implementation for level order insertion
// We don't use here treenode for queue
typedef struct Qnode{// It's Linked list part
    TreeNode* treenode;
    struct Qnode* next; 
}Qnode;
typedef struct Queue{
    Qnode*front,*rear;
}Queue;
Qnode* createQnode(TreeNode*t){
    Qnode* newnode = (Qnode*)malloc(sizeof(Qnode));
    newnode->treenode = t;
    newnode->next = NULL;
    return newnode;
}
Queue *createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}
void enqueue(Queue* q, TreeNode*t) {
    Qnode* new_node = createQnode(t);
    if (q->rear == NULL) {
        q->front = q->rear = new_node;
        return;
    }

    q->rear->next = new_node;
    q->rear = new_node;
}
TreeNode* dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue Underflow\n");
        return NULL;
    }
    Qnode* temp = q->front;
    TreeNode* node = temp->treenode;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return node;
}
int isEmpty(Queue* q) {
    return q->front == NULL;
}
TreeNode* insertCBT(TreeNode* root, int val, Queue*q){
    TreeNode* newNode = createNode(val);
    if (!root)
    {
        root = newNode;
        enqueue(q,root);// The root is here
        return root;
    }
     while (!isEmpty(q)) {
        TreeNode* frontNode = q->front->treenode;
        if (!frontNode->left) {// check for left
            frontNode->left = newNode;
            enqueue(q, newNode);
            break;
        } else if (!frontNode->right) {
            frontNode->right = newNode;
            enqueue(q, newNode);
            dequeue(q); // Front node is now full
            break;
        } else {// Both children is full
            dequeue(q); // Move to next node in level
        }
    }
    return root;
    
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
    Queue* q = createQueue();
    int val;
    while (fscanf(fp, "%d", &val) == 1) {
        root = insertCBT(root,val,q);
    }
    fclose(fp);
    preorder(root);
    printf("\n");
    inorder(root);
    printf("\n");

    postorder(root);
    printf("\n");

    return 0;
}