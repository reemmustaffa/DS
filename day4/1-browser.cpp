#include<bits/stdc++.h>
using namespace std;

struct Node {
     string url;
     string title;
     Node* prev;
     Node* next;
};

class Browser{
    private:
        Node* head;
        Node* tail;
        Node* current;

    public:
        Browser(){
            head=tail=current=NULL;
        }


        void visitPage(string t)
        {
            Node* newNode=new Node();
            newNode->title=t;
            newNode->next=NULL;
            newNode->prev=NULL;

            //first node
            if(head==NULL){
                head=tail=current=newNode;
                return;
            }

            Node* temp=current->next;
            while(temp!=NULL){
                Node* newNode=temp->next;
                delete temp;
                temp=newNode;
            }

            current->next=NULL;
            tail=current;

            newNode->prev=tail;
            tail->next=newNode;
            current=newNode;
            tail=newNode;

        }

        void goBack(){
            if(current!=NULL && current->prev!=NULL){
                current=current->prev;
            }
        }

        void goForward(){
            if(current!=NULL && current->next!=NULL){
                current=current->next;
            }
        }

        void showCurrentPage(){

            if(current==NULL)
            {
                cout<<"No current page  "<<endl;
                return;
            }
            cout<<current->title<<endl;
        }

        void displayHistory(){
            Node* temp=head;
            while(temp!=NULL)
            {
                cout<<temp->title<<"<->";
                temp=temp->next;
            }
            cout<<endl;
        }

        void clearHistory(){
            Node* temp=head;
            while(temp!=NULL){
                Node* newNode=temp->next;
                delete temp;
                temp=temp->next;
            }
            current=tail=head=NULL;
        }

        ~Browser(){
            clearHistory();
        }


};


int main()
{

    int choice;
    string title;

    Browser browser;

    do
    {
        cout << "1 visit page\n";
        cout << "2 go back\n";
        cout << "3 go forward \n";
        cout << "4 show current page\n";
        cout << "5. display history\n";
        cout << "6. clear history \n";
        cout << "7. exit \n";

        cout << "enter choice : ";
        cin>>choice;

        switch(choice)
        {
        case 1:
            cout<<"Enter the title : ";
            cin.ignore();
            getline(cin,title);

            browser.visitPage(title);
            break;

        case 2:
            browser.goBack();
            break;
        case 3:
            browser.goForward();
            break;
        case 4:
            browser.showCurrentPage();
            break;
        case 5:
            browser.displayHistory();
            break;
        case 6:
            browser.clearHistory();
            break;
        case 7:
            cout<<"Good Bye ! "<<endl;
            break;
        default:
            cout<<"Invalid choice "<<endl;

        }
    }while(choice!=7);
    return 0;
}
