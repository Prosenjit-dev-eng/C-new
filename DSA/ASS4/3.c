#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ---------- STACK IMPLEMENTATION ----------
typedef struct Node
{
    int data;
    struct Node *next;
} Node;

Node *createNode(int val)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}

int isEmpty(Node *top)
{
    return (top == NULL);
}

void push(Node **top, int val)
{
    Node *newNode = createNode(val);
    newNode->next = *top;
    *top = newNode;
}

int pop(Node **top)
{
    if (*top == NULL)
    {
        printf("Stack underflow\n");
        return 0;
    }
    Node *temp = *top;
    int val = temp->data;
    *top = (*top)->next;
    free(temp);
    return val;
}

// ---------- POLISH NOTATION EVALUATION ----------
int isOperator(char *s)
{
    return (!strcmp(s, "+") || !strcmp(s, "-") || !strcmp(s, "*") || !strcmp(s, "/"));
}

int applyOp(char *op, int a, int b)
{
    if (!strcmp(op, "+"))
        return a + b;
    if (!strcmp(op, "-"))
        return a - b;
    if (!strcmp(op, "*"))
        return a * b;
    if (!strcmp(op, "/"))
        return a / b;
    return 0;
}

int evaluatePolish(char tokens[][20], int n)
{
    Node *stack = NULL;
    for (int i = n - 1; i >= 0; i--)
    {
        if (!isOperator(tokens[i]))
        {
            push(&stack, atoi(tokens[i]));
        }
        else
        {
            int x = pop(&stack);
            int y = pop(&stack);
            push(&stack, applyOp(tokens[i], x, y));
        }
    }
    return pop(&stack);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 0;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp)
    {
        printf("File open failed\n");
        return 0;
    }

    char tokens[100][20];
    int n = 0;
    while (fscanf(fp, "%s", tokens[n]) == 1)
        n++;
    fclose(fp);

    int result = evaluatePolish(tokens, n);
    printf("Result = %d\n", result);
    return 0;
}
