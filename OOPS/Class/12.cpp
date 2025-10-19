#include<iostream>
using namespace std;
// 12.	Design the class(es) for the following scenario:
// •	An item list contains item code, name, rate, and quantity for several items.
// •	Whenever a new item is added in the list uniqueness of item code is to be checked. 
// •	Time to time rate of the items may change. 
// •	Whenever an item is issued or received existence of the item is checked and quantity is updated. 
// •	In case of issue, availability of quantity is also to be checked.
// •	User may also like to know price/quantity available for an item.
#define max_item 100
class ItemList;
class Item{
    int item_code;
    string name;
    float rate;
    int qty;
    friend class ItemList;
    public:
    // Default constructor, must be written
    Item(){
        item_code = 0;
        name = "";
        rate = 0.0;
        qty = 0;
    }
    Item(int ic, string n, float r, int q){
        item_code = ic;
        name = n;
        rate = r;
        qty = q;
    }
};

class ItemList{
    Item arr[max_item];
    int cnt;// to track number of items
    public:
    ItemList(){
        cnt = 0;
    }
    void addItem(int ic, string n,float r, int q){
        if(cnt >= max_item){
            cout<<"Item list is full"<<endl;
            return;
        }
        // Check for uniqueness
        for (int i = 0; i < cnt; i++)
        {
            if(arr[i].item_code == ic){
                cout<<"Item already present"<<endl;
                return;
            }
        }
        arr[cnt++] = Item(ic,n,r,q);
        cout<<"Item added successfully"<<endl;
        
    }
    void updateRate(int ic,float newrate){
        for (int i = 0; i < cnt; i++)
        {
            if (arr[i].item_code == ic)
            {
                arr[i].rate = newrate;
                cout<<"Rate updates successfully"<<endl;
                return;
            }
            
        }
        cout<<"Item not found"<<endl;
        
    }
    void issueItem(int ic,int q){// Issueitem = reduce quantity
        for (int i = 0; i < cnt; i++)
        {
            if (arr[i].item_code == ic)
            {
                if(arr[i].qty >= q){
                    arr[i].qty -= q;
                    cout << "Issued " << q << " units successfully.\n";
                }
                else
                {
                    cout<<"Not enough quantity"<<endl;
                }
                
            }
            
        }
        cout<<"Item not found"<<endl;
        
    }

    void receiveItem(int ic, int q) {
        for (int i = 0; i < cnt; i++) {
            if (arr[i].item_code == ic) {
                arr[i].qty += q;
                cout << "Received " << q << " units successfully.\n";
                return;
            }
        }
        cout << "Item not found!\n";
    }
    void availiablity(int ic){
        for (int i = 0; i < cnt; i++)
        {
            if (arr[i].item_code == ic)
            {
                cout<<"Price: "<<arr[i].rate<<endl;
                cout<<"Quantity: "<<arr[i].qty<<endl;
                return;
            }
            
        }
        cout<<"Item not found"<<endl;
    }
};
int main()
{
    ItemList stock;
    stock.addItem(101,"Pencil",3.00,5);
    stock.addItem(102,"Paper",1.00,6);
    stock.addItem(103,"Pen",5.00,20);
    stock.addItem(104,"Board",70.00,4);
    stock.addItem(105,"Notebook",20.00,5);
    stock.updateRate(105,25.00);
    stock.availiablity(105);
    return 0;
}