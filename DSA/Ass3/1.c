#include <stdio.h>
#include<stdlib.h>
#define max_size 100000
// Stack using array
// int **stack means "pointer to a pointer to int". That would be needed if your function itself was going to change what stack points to (e.g., dynamically allocating a new array and making stack point there).
void push(int stack[], int *top,int val){// *top bcz we change the top
    (*top) ++;
    stack[(*top)] = val;
}
int pop(int stack[],int *top){
    if ((*top) == -1)
    {
        printf("The stack is empty\n");
        return -1;
    }
    return stack[(*top)--];
    
}
int main()
{
    int stack[max_size];
    int top = -1;

    push(stack,&top,3);
    push(stack,&top,5);
    push(stack,&top,0);
    push(stack,&top,12);
    push(stack,&top,4);
    push(stack,&top,19);
    push(stack,&top,26);

    while (1)
    {
        int y = pop(stack,&top);
        if(y == -1) break;
        printf("%d\n",y); 
    }
    
    return 0;
}