#include <stdio.h>
#include <stdlib.h>
#include<string.h>
typedef struct QNode
{
    char data;
    struct QNode *next;
} QNode;

QNode *createQNode(char c)
{
    QNode *newNode = (QNode *)malloc(sizeof(QNode));
    newNode->data = c;
    newNode->next = NULL;
    return newNode;
}

int isEmptyQ(QNode *front)
{
    return (front == NULL);
}

void enqueue(QNode **front, QNode **rear, char c)
{
    QNode *newNode = createQNode(c);
    if (*rear == NULL)
    {
        *front = *rear = newNode;
    }
    else
    {
        (*rear)->next = newNode;
        *rear = newNode;
    }
}

char dequeue(QNode **front, QNode **rear)
{
    if (*front == NULL)
        return '\0';
    QNode *temp = *front;
    char val = temp->data;
    *front = (*front)->next;
    if (*front == NULL)
        *rear = NULL;
    free(temp);
    return val;
}

int sizeQ(QNode *front)
{
    int n = 0;
    while (front)
    {
        n++;
        front = front->next;
    }
    return n;
}
int isForm_w_hash_w(char *s)
{
    QNode *f1 = NULL, *r1 = NULL, *f2 = NULL, *r2 = NULL;
    int i = 0;
    while (s[i] && s[i] != '#')
        enqueue(&f1, &r1, s[i++]);
    if (s[i] != '#')
        return 0;
    i++;
    while (s[i])
        enqueue(&f2, &r2, s[i++]);

    if (sizeQ(f1) != sizeQ(f2))
        return 0;
    while (!isEmptyQ(f1) && !isEmptyQ(f2))
    {
        if (dequeue(&f1, &r1) != dequeue(&f2, &r2))
            return 0;
    }
    return 1;
}
int isForm_ww(const char *s)
{
    int len = strlen(s);
    if (len % 2 != 0)
        return 0;
    QNode *f1 = NULL, *r1 = NULL, *f2 = NULL, *r2 = NULL;
    for (int i = 0; i < len / 2; i++)
        enqueue(&f1, &r1, s[i]);
    for (int i = len / 2; i < len; i++)
        enqueue(&f2, &r2, s[i]);
    while (!isEmptyQ(f1))
    {
        if (dequeue(&f1, &r1) != dequeue(&f2, &r2))
            return 0;
    }
    return 1;
}
int isForm_w_hash_wReverse(const char *s)
{
    QNode *f = NULL, *r = NULL;
    char stack[100];
    int top = -1;
    int i = 0;
    while (s[i] && s[i] != '#')
        enqueue(&f, &r, s[i++]);
    if (s[i] != '#')
        return 0;
    i++;
    while (s[i])
        stack[++top] = s[i++];

    if (sizeQ(f) != top + 1)
        return 0;
    while (!isEmptyQ(f))
    {
        if (dequeue(&f, &r) != stack[top--])
            return 0;
    }
    return 1;
}
int main()
{
    char s1[] = "abc#abc";
    char s2[] = "abab";
    char s3[] = "abc#cba";

    printf("%s -> w#w ? %s\n", s1, isForm_w_hash_w(s1) ? "YES" : "NO");
    printf("%s -> ww ? %s\n", s2, isForm_ww(s2) ? "YES" : "NO");
    printf("%s -> w#w' ? %s\n", s3, isForm_w_hash_wReverse(s3) ? "YES" : "NO");

    return 0;
}
