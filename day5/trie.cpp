#include<bits/stdc++.h>
using namespace std;

struct TrieNode
{
TrieNode* children[26];
bool isEndOfWord;
};


TrieNode* createNode()
{
    TrieNode* newNode=new TrieNode();

    for(int i=0;i<26;i++)
    {
        newNode->children[i]=NULL;
    }

    newNode->isEndOfWord=false;
    return newNode;
}

void insert(TrieNode* root,string key)
{
    TrieNode* temp=root;

    for(int i=0;i<key.length();i++)
    {
        int index=key[i]-'a';

        if(temp->children[index]==NULL)
        {
            temp->children[index]=createNode();
        }
        temp=temp->children[index];
    }
    temp->isEndOfWord=true;
}

bool search(TrieNode* root,string key)
{
    TrieNode* temp=root;

    for(char c:key)
    {
        int index=c-'a';
        if(temp->children[index]==NULL)
            return false;

        temp=temp->children[index];
    }

    return temp->isEndOfWord;
}

void printWords(TrieNode* root, string prefix, int& count)
{
    if(count >= 10)
        return;

    if(root->isEndOfWord)
    {
        cout << count + 1 << ". " << prefix << endl;
        count++;
    }

    for(int i = 0; i < 26; i++)
    {
        if(count >= 10)
            return;

        if(root->children[i] != nullptr)
        {
            char nextChar = 'a' + i;

            printWords(root->children[i],
                       prefix + nextChar,
                       count);
        }
    }
}


void autoComplete(TrieNode* root, string prefix)
{
    TrieNode* temp = root;

    for(char c : prefix)
    {
        int index = c - 'a';

        if(temp->children[index] == NULL)
        {
            cout << "No suggestions found!" << endl;
            return;
        }

        temp = temp->children[index];
    }

    int count = 0;

    cout << "Auto complete Suggestions:" << endl;

    printWords(temp, prefix, count);

    if(count == 0)
        cout << "No suggestions found!" << endl;
}

void loadDictionary(TrieNode* root)
{
    ifstream file("dictionary.txt");

    if(!file.is_open())
    {
        cout << "Cannot open dictionary file!" << endl;
        return;
    }

    string word;
    int count = 0;

    while(file >> word)
    {
        insert(root, word);
        count++;
    }

    file.close();

    cout <<count<< " words loaded successfully!"<< endl;
}

int main()
{
    TrieNode* root = createNode();

    loadDictionary(root);

    int choice;
    string word;

    do
    {
        cout << "\n===== English Dictionary =====\n";
        cout << "1. Search Word \n";
        cout << "2. Auto complete \n";
        cout << "3. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                cout << "Enter word: ";
                cin >> word;

                if(search(root, word))
                    cout << "Word found!" << endl;
                else
                    cout << "Word not found!" << endl;

                break;

            case 2:
                cout << "Enter prefix: ";
                cin >> word;

                autoComplete(root, word);

                break;

            case 3:
                cout << "Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while(choice != 3);

    return 0;
}
