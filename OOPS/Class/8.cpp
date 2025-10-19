#include<iostream>
using namespace std;
#define maxsize 100
class Stack{
    int top;
    int arr[maxsize];
    public:
    Stack(){
        top = -1;
    }
    bool isEmpty(){
        return (top<0);
    }
    bool isFull(){
        return (top>=(maxsize-1));
    }
    void push(int x){
        if (isFull())
        {
            cout<<"Overflow"<<endl;
            return;
        }
        else
        {
            top++;
            arr[top] = x;
            cout<<x<<" is pushed to Stack"<<endl;
            return;
        }
        
    }
    int pop(){
        if (isEmpty())
        {
            cout<<"Underflow"<<endl;
            return -1;
        }
        else
        {
            return arr[top--];
        }
        
    }
    int Top(){
        if (isEmpty())
        {
            cout<<"Empty Stack"<<endl;
            return -1;
        }
        return arr[top];
    }
    int size(){
        return (top+1);
    }
};
int main()
{
    Stack s;
    s.push(5);
    s.push(6);
    s.push(7);
    s.push(8);
    s.push(9);
    cout<<s.pop()<<endl;
    cout<<s.Top()<<endl;

    return 0;
}