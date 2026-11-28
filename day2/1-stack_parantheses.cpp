#include <iostream>
using namespace std;


class Stack{
    int top;
    int size;
    char *arr;

    public:
    Stack(int n){
        top=-1;
        size=n;
        arr=new char[size];
    }
    void push(char c){
        if(top>=size-1) cout<<"the stack is full " <<endl;
        else{
            top++;
            arr[top]=c;
        }
    }
    void pop(){
        if(top==-1) cout<<"the stack is empty " <<endl;
        else{
            top--;
        }
    }
    char peek(){
        return arr[top];
    }
    bool chackParnthese(const char str[]){
        for(int i=0;str[i]!='\0';i++){
            if(str[i]=='('|| str[i]=='{'||str[i]=='['){
                push(str[i]);
               }else if(str[i]==')'|| str[i]=='}'||str[i]==']'){
                   if(top==-1) return false;

                   char open=peek();
                   pop();
                   if((str[i]==')'&& open != '(') || (str[i]=='}' && open!='{') || (str[i]==']' && open!='['))
                    return false;
               }
        }
        return (top==-1);

    }
    ~Stack(){
        delete []arr;
    }


};

int main()
{
    Stack s1(10);
    Stack s2(10);
    cout<<s1.chackParnthese("({[]})")<<endl;
    cout<<s2.chackParnthese("([)]")<<endl;
    return 0;
}
