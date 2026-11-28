#include<bits/stdc++.h>
using namespace std;

struct Node
{
    int versionID;
    string text;
    string operation;
     Node* prev;
     Node* next;
};

class Text
{
private:

    Node* head;
    Node* tail;
    Node* current;
    int nextVersionID = 1;

    void addVersion(string textstring,string op)
    {
        Node* newNode=new Node();
        newNode->text=textstring;
        newNode->versionID=nextVersionID++;
        newNode->operation=op;
        newNode->next=NULL;
        newNode->prev=NULL;

        if(head==NULL)
        {
            head=current=tail=newNode;
            return;
        }
        Node* temp=current->next;
        while(temp!=NULL)
        {
            Node* newNode=temp->next;
            delete temp;
            temp=newNode;
        }

        current->next=NULL;
        tail=current;

        newNode->prev=tail;
        tail->next=newNode;
        tail=newNode;
        current=newNode;

    }

public:
    Text()
    {

        current=head=tail=NULL;
    }

    void insertText(string t)
    {
        string oldText = "";

        if(current != NULL)
            oldText = current->text;

        addVersion(oldText + t, "Insert");
    }

    void deleteText(int p,int count)
    {
        if(current==NULL)
        {
            cout<<"you can not delete text " <<endl;
            return;
        }

        string newText=current->text;
        if(p<0 || p>= newText.length() || count<=0)
            return;

        newText.erase(p,count);
        addVersion(newText,"Delete");
    }

    void replaceText(string oldPart,string newPart)
    {
        if(current==NULL)
        {
            cout<<"you can not replace text " <<endl;
            return;
        }
        string newtext=current->text;

        int pos=newtext.find(oldPart);

        if(pos== string::npos) return;

        newtext.replace(pos,oldPart.length(),newPart);
        addVersion(newtext,"Replace");
    }
    void undo()
    {
        if(current==NULL || current->prev==NULL)
        {
            cout<<"can not undo "<<endl;
            return;
        }
        current=current->prev;
        showCurrentText();
    }

    void redo()
    {
        if(current==NULL || current->next==NULL)
        {
            cout<<"can not redo "<<endl;
            return;
        }
        current=current->next;
        showCurrentText();
    }

    void showCurrentText()
    {
        if(current==NULL){
            cout<<"Text editor is empty "<<endl;
            return;
        }
        cout<<"current text : "<<current->text<<endl;
    }

    void displayVersions()
    {
        Node* temp=head;

        while(temp!=NULL)
        {
            cout <<temp->versionID<< " : " <<temp->text << endl;
            temp=temp->next;
        }
        cout<<endl;
    }


    void clearHistory()
    {
        Node* temp=head;

        while(temp!=NULL)
        {
            Node* newNode=temp->next;
            delete temp;
            temp=newNode;
        }
        current=head=tail=NULL;
    }
    ~Text()
    {
        clearHistory();
    }
};

int main()
{

    Text text;

    int choice;
    string t,oldPart,newPart;
    int pos,count;

    do
    {
         cout << "\n--- Text Editor ---\n";
         cout << "1. Insert text\n";
         cout << "2. Delete characters \n";
         cout << "3. Replace text\n";
         cout << "4. Undo\n";
         cout << "5. Redo\n";
         cout << "6. Show current text\n";
         cout << "7. Display versions\n";
         cout << "8. Clear history \n";
         cout << "9. Exit\n";

         cout << "Enter choice: ";
         cin>>choice;

         switch(choice)
         {
         case 1:
            cout<<"Enter the text : "<<endl;
            cin.ignore();
            getline(cin,t);
            text.insertText(t);
            break;

         case 2:
             cout<<"Enter the position : ";
              cin.ignore();
             cin>>pos;
             cout<<"Enter count  :";
              cin.ignore();
             cin>>count;
            text.deleteText(pos,count);
            break;

         case 3:
            cout<<"Enter old part : ";
             cin.ignore();
            getline(cin,oldPart);
            cout<<"Enter new part : ";
            getline(cin,newPart);
            text.replaceText(oldPart,newPart);
            break;

         case 4:
            text.undo();
            break;

         case 5:
            text.redo();
            break;

         case 6:
            text.showCurrentText();
            break;

         case 7:
            text.displayVersions();
            break;

         case 8:
            text.clearHistory();
            break;

         case 9:
            cout<<"Good Bye !"<<endl;
            break;

         default:
            cout<<"Invalid choice "<<endl;
            break;
         }
    }while(choice!=9);
    return 0;
}
