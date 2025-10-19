#include<bits/stdc++.h>
using namespace std;
class LinkedList;
class Node{
    int data;
    Node* next;
    friend class LinkedList;
    public:
    Node(int val){
        data = val;
        next = NULL;
    }
};
class LinkedList{
    Node* head;
    public:
    LinkedList(){
        head = NULL;
    }
    void insertAtHead(int val);
    void insertAtTail(int val);
    void deleteNode(int val);
    void display();
};
void LinkedList::insertAtHead(int val){
    Node* new_node = new Node(val);
    new_node->next = head;
    head = new_node;
}
void LinkedList::insertAtTail(int val){
    Node* new_node = new Node(val);
    if (head == NULL)
    {
        head = new_node;
    }
    Node* temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    new_node->next = NULL;
    temp->next = new_node;
    
}
void LinkedList::deleteNode(int val){
        if (head == NULL) {
            cout << "List is empty!\n";
            return;
        }

        // If first node needs to be deleted
        if (head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* curr = head;
        Node* prev = NULL;

        while (curr != NULL && curr->data != val) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == NULL) {
            cout << "Value not found!\n";
            return;
        }

        prev->next = curr->next;
        delete curr;
}
void LinkedList::display(){
    Node*temp = head;
    while (temp!=NULL)
    {
        cout<<temp->data<<"->";
        temp = temp->next;
    }
    cout<<"NULL"<<endl;
}
int main()
{
    LinkedList ll;
    ll.insertAtHead(5);
    ll.insertAtHead(6);
    ll.insertAtTail(8);
    ll.insertAtHead(1);
    ll.display();
    return 0;
}