#include<bits/stdc++.h>
using namespace std;
#define SIZE 5000

struct Product {
    string barcode;
    string name;
    string category;
    double price;
    int quantity;
};

struct Node
{
    Product data;
    Node* next;
};

Node* table[SIZE];

void init()
{
    for(int i=0;i<SIZE;i++)
        table[i]=NULL;
}

int hashFunction(string key)
{
    int hash=0;

    for(char c : key)
    {
        hash = (hash * 31 + c) % SIZE;
    }

    return hash;
}


void insert(Product p)
{
    Node* newNode=new Node();
    newNode->data=p;
    newNode->next=NULL;

    int index=hashFunction(p.barcode);

    if(table[index]==NULL)
    {
        table[index]=newNode;
    }else
    {
        Node* temp=table[index];
        while(temp->next!=NULL)
            temp=temp->next;

        temp->next=newNode;
    }


}


Node* search(string barcode)
{
    int index=hashFunction(barcode);

    Node* temp=table[index];

    while(temp!=NULL)
    {
        if(temp->data.barcode==barcode) return temp;
        temp=temp->next;
    }
    return NULL;
}

void updatePrice(string barcode,double newPrice)
{
    Node* temp=search(barcode);

    if(temp==NULL) {
        cout<<"Product not found "<<endl;
        return;
    }
    temp->data.price=newPrice;
}

void updateQuantity(string barcode, int newQuantity)
{
    Node* temp=search(barcode);
    if(temp==NULL) {
        cout<<"Product not found "<<endl;
        return;
    }
    temp->data.quantity=newQuantity;

}
void deleteProduct(string barcode)
{
    int index=hashFunction(barcode);

    Node* temp=table[index];
    Node* prev=NULL;

    while(temp!=NULL)
    {
        if(temp->data.barcode==barcode)
        {
            if(prev==NULL)
        {
            table[index]=temp->next;
        }else{
            prev->next=temp->next;
        }

        delete temp;
        }
        prev=temp;
        temp=temp->next;
    }
}

void display()
{
    for(int i = 0; i < SIZE; i++)
    {
        Node* temp=table[i];

        while(temp!= NULL)
        {
            cout << "Barcode: " << temp->data.barcode << endl;
            cout << "Name: " << temp->data.name << endl;
            cout << "Category: " << temp->data.category << endl;
            cout << "Price: " << temp->data.price << endl;
            cout << "Quantity: " << temp->data.quantity << endl;

            cout << "----------------------" << endl;

            temp=temp->next;
        }
    }
}

void loadProducts()
{
    ifstream file("products.txt");

    if(!file.is_open())
    {
        cout << "Cannot Open File!" << endl;
        return;
    }

    Product p;

    while(file >> p.barcode >> p.name >> p.category
               >> p.price >> p.quantity)
    {
        insert(p);
    }

    file.close();

    cout << "Products Loaded Successfully!" << endl;
}


int main()
{
    init();

    loadProducts();

    int choice;
    string barcode;
    double price;
    int quantity;

    do
    {
        cout << "\n===== Supermarket Inventory =====\n";

        cout << "1. Add Product\n";
        cout << "2. Search Product\n";
        cout << "3. Update Price\n";
        cout << "4. Update Quantity\n";
        cout << "5. Delete Product\n";
        cout << "6. Display Products\n";
        cout << "7. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
            {
                Product p;

                cout << "Enter Barcode: ";
                cin >> p.barcode;

                cout << "Enter Name: ";
                cin >> p.name;

                cout << "Enter Category: ";
                cin >> p.category;

                cout << "Enter Price: ";
                cin >> p.price;

                cout << "Enter Quantity: ";
                cin >> p.quantity;

                insert(p);
                break;
            }

            case 2:
            {
                cout << "Enter Barcode: ";
                cin >> barcode;

                Node* result = search(barcode);

                if(result != NULL)
                {
                    cout << "Product Found!\n";
                    cout << "Name: " << result->data.name << endl;
                    cout << "Category: " << result->data.category << endl;
                    cout << "Price: " << result->data.price << endl;
                    cout << "Quantity: " << result->data.quantity << endl;
                }
                else
                {
                    cout << "Product Not Found!\n";
                }

                break;
            }

            case 3:
            {
                cout << "Enter Barcode: ";
                cin >> barcode;

                cout << "Enter New Price: ";
                cin >> price;

                updatePrice(barcode, price);
                break;
            }

            case 4:
            {
                cout << "Enter Barcode: ";
                cin >> barcode;

                cout << "Enter New Quantity: ";
                cin >> quantity;

                updateQuantity(barcode, quantity);
                break;
            }

            case 5:
            {
                cout << "Enter Barcode: ";
                cin >> barcode;

                deleteProduct(barcode);
                break;
            }

            case 6:
                display();
                break;

            case 7:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 7);

    return 0;
}
