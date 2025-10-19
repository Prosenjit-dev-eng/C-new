#include <stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct Node
{
    char c;
    struct Node*next;
}Node;
// 7->14->28, here top = 7
Node *createNode(char ch){
    Node *new_Node = (Node*)malloc(sizeof(Node));
    new_Node->c = ch;
    new_Node->next = NULL;
    return new_Node;

}
int isEmpty(Node *top){
    if (top == NULL)
    {
        return 1;
    }
    return 0;
}
// Linked-list-based → usually always false (unless memory exhausted).
int isFull(char ch){
    Node *newNode = createNode(ch);
    if (newNode == NULL)
    {
        // printf("Over flow\n");
        return 1;
    }
    return 0;
}
void push(Node **top, char ch){
    // Create Node
    if (isFull(ch))
    {
        printf("Overflowing\n");
        return;
    }
    
    Node *new_Node = createNode(ch);
    new_Node->next = *top;// newnode  is a pointer itself, so it's equals to pointer & top pointer is the type of Node* also
    // only top = Node **,
//  top → address of the top pointer (Node**)

// *top → the top pointer itself (Node*)

// **top → the actual Node object (Node)
*top = new_Node;
    
}
void pop(Node **top){
    if (isEmpty(*top))
    {
        printf("Underflowing");
        return;
    }
    Node *temp = *top;
    (*top) = (*top)->next;
    free(temp);
}
char Top(Node *top){
    return top->c;
}
int validParenthesis(Node **stack,char str[]){
    int n = strlen(str);
    char t = Top(*stack);
    for (int i = 0; i < n; i++)
    {

        // If 1st , 2nd , 3rd bracket's 1st brackets
        if (str[i] == '(' || str[i] == '{' || str[i] == '[')
        {
            push(stack,str[i]);// see in push we have **top, so here we pass **stack,so in parameter we only need stack not &stack
        }
        else if (isEmpty(*stack))
        {
            return 0;
        }
        
        else
        {
            if ((str[i] == ')' && t == '(') || (str[i] == '}' && t == '{') || (str[i] == ']' && t == '['))
            {
                pop(stack);
            }
            return 0;
            
        }
        return 1;

        
    }
    
    
}
int main()
{
    // Node *top = NULL;
    // pop(&top);
    // push(&top,'a');
    // printf("%c",Top(top));
    Node *stack;
    char str[] = "(){[]}";
    if (validParenthesis(&stack,str))
    {
        printf("Valid\n");
    }
    else printf("Invalid\n");
    return 0;
}