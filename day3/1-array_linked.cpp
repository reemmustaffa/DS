#include<bits/stdc++.h>
using namespace std;

struct Node {
    string word;
    Node* next;
};


Node* dictionary[26];
Node* head=NULL;

void insert_word();
void delete_word();
void search_word();
void displayLetterWords();
void displayAllWords();
void countWordsByLetter();
void  countAllWords();
void findLongestWord();

int main()
{
    int choice;

    for(int i=0;i<26;i++)
        dictionary[i]=NULL;

    do{
        cout<<"===== DITIONARY MENU ====="<<endl;
        cout << "1. Insert Word" << endl;
        cout << "2. Delete Word" << endl;
        cout << "3. Search Word" << endl;
        cout << "4. Display Words by Letter " << endl;
        cout << "5. Display All Dictionary " << endl;
        cout << "6. Count Words by Letter" << endl;
        cout << "7. Count All Words" << endl;
        cout << "8. Find Longest Word" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: "<<endl;
        cin>>choice;

        switch(choice)
        {
        case 1:
            insert_word();
            break;
        case 2:
            delete_word();
            break;
        case 3:
            search_word();
            break;
        case 4:
            displayLetterWords();
            break;
        case 5:
            displayAllWords();
            break;
        case 6:
            countWordsByLetter();
            break;
        case 7:
             countAllWords();
             break;
        case 8:
            findLongestWord();
            break;
        case 0:
            cout<<"Good Bye !"<<endl;
            break;
        default:
            cout<<"Invalid choice !" <<endl;
            break;

        }
    }while(choice!=0);

    return 0;
}


void insert_word(){
    string word;

    cout<<"Enter the word : ";
    cin>>word;

     int index = toupper(word[0]) - 'A';

    Node* newNode = new Node;
    newNode->word = word;
    newNode->next = dictionary[index];
    dictionary[index] = newNode;
    head=newNode;

}

void delete_word() {
    string wordd;

    cout << "Enter the word to delete: ";
    cin >> wordd;

    int index = toupper(wordd[0]) - 'A';
    Node* temp = dictionary[index];
    Node* prev = NULL;

    while (temp != NULL && temp->word != wordd) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Word not found!" << endl;
        return;
    }
    if (prev == NULL) {
        dictionary[index] = temp->next;
    }
    else {
        prev->next = temp->next;
    }

    delete temp;
}

void search_word(){
    string wordd;

    cout<<"Enter the word you search for : ";
    cin>>wordd;

    int index = toupper(wordd[0]) - 'A';
    head=dictionary[index];

    Node* temp=head;

    while(temp!=NULL){
        if(temp->word==wordd){
            cout<<"the word you search "<<wordd<<endl;
            return;
        }
        temp=temp->next;
    }

}

void displayLetterWords(){
    char letter;
    int found =0;

    cout<<"Enter the letter : ";
    cin>>letter;

    int index = toupper(letter) - 'A';
    head=dictionary[index];

    Node* temp=head;

    cout<<"Word starting with "<<letter<<endl;
    while(temp!=NULL){
        cout << temp->word<<endl;
        temp = temp->next;
        found=1;
    }
    if(found==0) cout<<"the word with the letter "<<letter<<"not found"<<endl;

}


void displayAllWords(){
    Node* temp;

    for(int i=0;i<26;i++){
        head=dictionary[i];
        temp=head;
        cout<<char(i+'A')<<" --> ";
        while(temp!=NULL){
            cout<<temp->word<<" -> ";
            temp=temp->next;
        }
        cout<<"NULL\n";

    }
}


void countWordsByLetter(){
    char letter;
    int count=0;

    cout<<"Enter the letter : ";
    cin>>letter;

    int index = toupper(letter) - 'A';
    head=dictionary[index];
    Node* temp=head;

    while(temp!=NULL){
        count++;
        temp=temp->next;
    }

    if(count==0) cout<<"There is no word start with "<<letter<<endl;
    else cout<<"the number of word starting with "<<letter<<" = "<<count<<endl;
}


void countAllWords(){
    Node* temp;
    int count=0;

    for(int i=0;i<26;i++){
        head=dictionary[i];
        temp=head;
        while(temp!=NULL){
            count++;
            temp=temp->next;
        }
    }
    if(count==0) cout<<"There is no words in the dictionary "<<endl;
    else cout<<"The number of words = "<<count<<endl;
}


void findLongestWord()
{
    Node* temp;
    int max_length = 0;
    string max_word = "";

    for (int i = 0; i < 26; i++)
    {
        temp = dictionary[i];
        while (temp != NULL)
        {
            if (max_length < temp->word.length())
            {
                max_length = temp->word.length();
                max_word = temp->word;
            }
            temp = temp->next;
        }
    }

    if (max_word == "")
        cout << "The dictionary is empty "<< endl;
    else
        cout << "The longest word is: " << max_word << endl;
}

