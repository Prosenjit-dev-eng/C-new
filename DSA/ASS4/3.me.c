#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
typedef struct Node
{
    char c;
    struct Node* next;
}Node;

Node *createNode(char ch){
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node-> c = ch;
    new_node->next = NULL;
    return new_node;

}
// Bcz Stack has only top
typedef struct Stack{
    Node* top;
}Stack;


int isEmpty(Stack s){
    return (s.top == NULL);
}
// Stack s;
// s.top = NULL;
// in main we call it like this above, so single*
// Node *top = NULL;
// push(&top, 10); for only node
void push(Stack *s, char ch){
    Node* new_node = createNode(ch);
    new_node->next = s->top;
    s->top = new_node;
}
void pop(Stack *s){
    if (isEmpty(*s))
    {
        printf("Underflow\n");
        return;
    }
    Node* temp = s->top;
    s->top = s->top->next;
    free(temp);
    
}
char Top(Stack s){
    if (s.top == NULL) return '\0';
    return s.top->c;// Why -> s.top bcz it's a member of stack
    // so top-> nodechar c
}
// Infix to Prefix
int precedence(char ch){
    if (ch == '+' || ch == '-')
    {
        return 1;
    }
    else if (ch == '*' || ch == '/')
    {
        return 2;
    }
    else if (ch == '^')
    {
        return 3;
    }
    else{
        return 0; 
    } 
    
}
// For brackets & reversing the string

void reverse(char*str){
    int n = strlen(str);
    for (int i = 0; i < n/2; i++)
    {
        char temp = str[i];
        str[i] = str[n-i-1];
        str[n-i-1] = temp;
    }
    for (int i = 0; i < n; i++)
    {
        if (str[i] == '(')
        {
            str[i] = ')';
        }
        else if (str[i] == ')')
        {
            str[i] = '(';
            
        }
        
    }
    
}
void infixToPostfix(char *infix, char* postfix){
    Stack s;
    s.top = NULL;
    int k = 0;

    for (int i = 0; infix[i]!='\0'; i++)
    {
        char ch = infix[i];
        // Alphanumeric character = operand
        if(isalnum(ch)){
            postfix[k++] = ch;
        } 
        else if (ch == '(')
        {
            push(&s,ch);// Why & because it is single *, it has * top so**
        }
        else if (ch == ')')
        {
            while (!isEmpty(s) && Top(s) !='(')
            {
                postfix[k++] = Top(s);
                pop(&s);
            }
            if(!isEmpty(s)) pop(&s);//For'('
        }
        // precedence
        else
        {
            while (!isEmpty(s) && precedence((Top(s)))>precedence(ch))
            {
                postfix[k++] = Top(s);
                pop(&s);
            }
            push(&s,ch);
            
        }
        

    }
    while (!isEmpty(s))
    {
        postfix[k++] = Top(s);
        pop(&s);
    }
    postfix[k]='\0';
    
    
}
void infixToPrefix(char *infix,char* prefix){
    reverse(infix);
    char postfix[100];
    infixToPostfix(infix,postfix);
    reverse(postfix);
    strcpy(prefix, postfix);

}
int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 0;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("File open failed\n");
        return 0;
    }

    char infix[100], prefix[100];
    if (fgets(infix, sizeof(infix), fp) == NULL) {
        printf("Failed to read from file\n");
        fclose(fp);
        return 0;
    }
    fclose(fp);

    // Remove newline if present
    infix[strcspn(infix, "\n")] = '\0';

    infixToPrefix(infix, prefix);

    printf("Prefix expression: %s\n", prefix);
    return 0;
}