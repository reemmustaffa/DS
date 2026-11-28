#include<bits/stdc++.h>
using namespace std;


template <class T>
struct Node {
    T data;
    Node<T>* next;
 };

template <class T>
class Stack{
    private:
        Node<T>* top;
    public:
        Stack(){
            top=NULL;
        }

        void push(T value){
            Node<T>* newNode = new Node<T>();
            newNode->data=value;
            newNode->next=top;
            top=newNode;
        }

        bool isEmpty(){
            if(top==NULL) return true;
            else return false;
        }

        T pop(){
            if(isEmpty()) {
              cout << "Stack Underflow\n";
              return T{};
            }
            else{
                Node<T>* temp=top;
                T value = temp->data;
                top=temp->next;
                delete temp;
                return value;

            }
        }

        T peek(){
            if(isEmpty()) {
              cout << "Stack Underflow"<<endl;
              return T{};
            }else return top->data;
        }

        void display(){
            if(isEmpty()) {
              cout << "Stack Underflow"<<endl;
              return;
            }else{
                 Node<T>* temp=top;
                while(temp!=NULL){
                    cout<<temp->data<<" -> ";
                    temp=temp->next;
                }
            }
        }
        ~Stack(){
            while(top!=NULL){
            Node<T>* temp=top;
                top=top->next;
                delete temp;
            }
        }
};

void isBalanced(const string exp);
int precedence(char op);
bool isOperator(char ch);
string infixToPostfix(const string exp);
double applyOperator(double a, double b, char op);
double evaluatePostfix(const string exp);
void displaySteps(const string exp);

int main()
{
    int choice;
    string exp;
    string postfix;

    do {
        cout << "\n1. Enter Expression\n";
        cout << "2. Check Balanced Parentheses\n";
        cout << "3. Convert to Postfix\n";
        cout << "4. Evaluate Expression\n";
        cout << "5. Display Steps\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Enter expression: ";
            getline(cin, exp);
            break;

        case 2:
            isBalanced(exp);
            break;
        case 3:
            postfix = infixToPostfix(exp);
            cout << postfix << endl;
            break;
        case 4:
            cout << evaluatePostfix(postfix) << endl;
            break;
        case 5:
            displaySteps(postfix);
            break;
        case 6:
            cout<<"Good Bye !"<<endl;
            break;
        default:
            cout << "Wrong choice"<<endl;
        }

    } while(choice!= 6);

    return 0;
}


void isBalanced(const string exp){
    Stack<char>s;
        for(int i=0;exp[i]!='\0';i++){
            if(exp[i]=='('|| exp[i]=='{'||exp[i]=='['){
                s.push(exp[i]);
               }else if(exp[i]==')'|| exp[i]=='}'|| exp[i]==']'){
                   if(s.isEmpty()) return;

                   char open=s.peek();
                   s.pop();
                   if((exp[i]==')'&& open != '(') || (exp[i]=='}' && open!='{') || (exp[i]==']' && open!='['))
                   {
                       cout<<"The Expression is not balanced "<<endl;
                        return;
                   }
               }
        }
        if(s.isEmpty()) cout<<"The Expression is balanced "<<endl;

}

int precedence(char op)
{
    int pri=0;
    switch(op){
    case '+':
    case '-':
        pri=1;
        break;
    case '*':
    case '/':
        pri=2;
        break;
    case '^':
        pri=3;
        break;
    default:
        pri=0;
        break;
    }
    return pri;
}

bool isOperator(char ch) {
    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/' ||
           ch == '^';
}


string infixToPostfix(const string exp)
{
    Stack<char> s;
    string postfix;
    string token;
    stringstream ss(exp);

    while (getline(ss, token, ' ')) {

        if (token.empty())
            continue;
        if (isdigit(token[0])) {
            postfix += token + " ";
        }else {
            char c = token[0];
            if (isOperator(c)) {
                char topOp;

                while (!s.isEmpty()) {
                    topOp = s.peek();

                    if (topOp == '(')
                        break;

                    if (precedence(topOp) > precedence(c) ||
                        (precedence(topOp) == precedence(c) && c != '^')) {

                        postfix += topOp;
                        postfix += " ";
                        s.pop();
                    }
                    else {
                        break;
                    }
                }

                s.push(c);
            }

            else if (c == '(') {
                s.push(c);
            }

            else if (c == ')') {
                while (!s.isEmpty() && s.peek() != '(') {
                    postfix += s.peek();
                    postfix += " ";
                    s.pop();
                }

                if (!s.isEmpty())
                    s.pop();
            }
        }
    }

    while (!s.isEmpty()) {
        postfix += s.peek();
        postfix += " ";
        s.pop();
    }

    if (!postfix.empty() && postfix.back() == ' ')
        postfix.pop_back();

      return postfix;

}

double applyOperator(double a, double b, char op)
{
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/':
        if (b == 0)
            throw runtime_error("Division by zero");
        return a / b;
    case '^':
        return pow(a, b);
    default:
        throw runtime_error("Invalid operator");
    }
}

double evaluatePostfix(const string exp){
    Stack<double>s;
    string token;
    stringstream ss(exp);

    while(getline(ss,token,' ')){
        if(isdigit(token[0])){
            s.push(stod(token));
        }else
        {
            int b = s.pop();
            int a = s.pop();
            char c;

            c=token[0];
            s.push(applyOperator(a, b, c));

        }

    }
   return s.pop();
}

void displaySteps(const string exp){
    Stack<double>s;
    stringstream ss(exp);
    string token;
    int step=1;

    while(getline(ss,token,' ')){
        if(isdigit(token[0])){
            s.push(stod(token));
        }
        else{
            double b=s.pop();
            double a=s.pop();
            char c=token[0];
            double result = applyOperator(a, b,c);

            cout<<"step"<<step <<" : "<<a<<" "<<c<<" "<<b<<" = "<<result<<endl;
            step++;
            s.push(result);

        }
    }

     cout << "Final Result = " <<s.pop()<< endl;
}
