#include<bits/stdc++.h>
using namespace std;

struct PrintJob
{
    int jobID;
    string employeeName;
    string documentName;
    int numberOfPages;
    int submissionTime;
};

struct Node {
    PrintJob data;
    Node* next;
 };

class Stack{
    private:
        Node* top;
    public:
        Stack(){
            top=NULL;
        }

        void push(PrintJob value){
            Node* newNode = new Node();
            newNode->data=value;
            newNode->next=top;
            top=newNode;
        }

        bool isEmpty(){
            if(top==NULL) return true;
            else return false;
        }

        PrintJob pop(){
            if(isEmpty()) {
              cout << "Stack Underflow\n";
              return PrintJob{};
            }
            else{
                Node* temp=top;
                PrintJob value = temp->data;
                top=temp->next;
                delete temp;
                return value;

            }
        }

        PrintJob peek(){
            if(isEmpty()) {
              cout << "Stack Underflow"<<endl;
              return PrintJob{};
            }else return top->data;
        }

        void displayFailedJobs(){
            if(isEmpty()) {
              cout << "Stack Underflow"<<endl;
              return;
            }else{
                 Node* temp=top;
                while(temp!=NULL){
                   cout << temp->data.jobID << " "<<temp->data.employeeName << " "<< temp->data.documentName << endl;
                   temp=temp->next;
                }
            }
        }
    int size() {
        int count = 0;
        Node* temp = top;

        while (temp != NULL) {
            count++;
            temp = temp->next;
        }

        return count;
    }
        ~Stack(){
            while(top!=NULL){
            Node* temp=top;
                top=top->next;
                delete temp;
            }
        }
};

class Queue
{
private:
    Node* front;
    Node* rear;
    int completedJobs;
public:
    Queue(){
        front=rear=NULL;
        completedJobs=0;
    }

    void enqueue(PrintJob value){
        Node* newNode=new Node();
        newNode->data=value;
        newNode->next=NULL;

        if(front==NULL){
              rear=newNode;
              front=newNode;
        }
        else{
            rear->next=newNode;
            rear=newNode;
        }
    }

    void dequeue(){
        if(front==NULL){
            cout<<"The queue is empty ! "<<endl;
            return;
        }
        Node* temp=front;
        front=front->next;
        if(front==NULL){
            rear=NULL;
        }
        delete temp;

    }
    void displayPendingJobs(){
        if(front==NULL){
            cout<<"No pending jobs "<<endl;
            return;
        }else{
            Node* temp=front;
            while(temp!=NULL){
                cout << "Job ID: " << temp->data.jobID << endl;
                cout << "Employee: " << temp->data.employeeName << endl;
                cout << "Document: " << temp->data.documentName << endl;
                cout << "Pages: " << temp->data.numberOfPages << endl;
                cout << "-------------------\n";

                temp=temp->next;
            }
        }
    }

    void submitPrintJob(){
        PrintJob job;

       cout << "Enter Job ID: ";
        cin >> job.jobID;
        cin.ignore();

        cout << "Enter Employee Name: ";
        getline(cin, job.employeeName);

        cout << "Enter Document Name: ";
        getline(cin, job.documentName);

        cout << "Enter Number of Pages: ";
        cin >> job.numberOfPages;

        cout << "Enter Submission Time: ";
        cin >> job.submissionTime;
        enqueue(job);
    }

    void cancelPrintJob(int id){
        if(front==NULL){
            cout<<"There is no jobs "<<endl;
            return;
        }
        Node* temp=front;
        Node* prev=NULL;

        while(temp!=NULL && temp->data.jobID!=id){
            prev=temp;
            temp=temp->next;
        }
        if(temp==NULL){
            cout<<"job not found "<<endl;
            return;
        }

        if(temp==front){
            front=front->next;

            if(front==NULL) rear=NULL;
        }
        else{
            prev->next=temp->next;
            if(temp==rear) rear=prev;
        }
        delete temp;
    }

    void processPrintJob(){
        if(front==NULL){
            cout<<"There is no jobs "<<endl;
            return;
        }
        Node* temp=front;

        cout << "Printing Job ID: " << temp->data.jobID << endl;
        cout << "Employee: " << temp->data.employeeName << endl;
        cout << "Document: " << temp->data.documentName << endl;
        cout << "Pages: " << temp->data.numberOfPages << endl;
        completedJobs++;

        front=front->next;

        if(front==NULL) rear=NULL;
        delete temp;
    }


    int calculateTotalPages(){
        if(front==NULL){
            cout<<"There is no jobs "<<endl;
            return 0;
        }
        Node* temp=front;
        int total_pages=0;

        while(temp!=NULL){
            total_pages+=temp->data.numberOfPages;
            temp=temp->next;
        }
        return total_pages;
    }

    void simulatePrinterFailure(Stack& failedjobs)
    {
        if(front==NULL){
            cout<<"There is no jobs "<<endl;
            return;
        }
        Node* temp=front;
        PrintJob job=temp->data;

        front=front->next;
        if(front == NULL) rear=NULL;

        delete temp;
        failedjobs.push(job);

        cout << "Job "<< job.jobID<< " failed and moved to failed jobs stack.\n";
    }

    void retryFailedJob(Stack& failedjobs){
        if(failedjobs.isEmpty()) {
            cout<<"No failed jobs "<<endl;
            return;
        }

        PrintJob retry_job=failedjobs.pop();
        enqueue(retry_job);


    }

    void displayStatistics(Stack& failedJobs) {
    int count = 0;
    Node* temp = front;

    while (temp != NULL) {
        count++;
        temp=temp->next;
    }

    cout << "\n===== Print Statistics =====\n";
    cout << "Pending Jobs: " << count << endl;
    cout << "Completed Jobs: " << completedJobs << endl;
    cout << "Failed Jobs: " << failedJobs.size() << endl;
    cout << "Total Pending Pages: "
         << calculateTotalPages() << endl;
}


    ~Queue(){
        while(front!=NULL){
            Node* temp=front;
            front=front->next;
            delete temp;
        }
    }

};


int main()
{
    Queue q;
    Stack failedJobs;

    int choice;

    do
    {
        cout << "\n===== Printer Spooler System =====\n";
        cout << "1. Submit Print Job\n";
        cout << "2. Process Print Job\n";
        cout << "3. Display Pending Jobs\n";
        cout << "4. Cancel Print Job\n";
        cout << "5. Simulate Printer Failure\n";
        cout << "6. Retry Failed Job\n";
        cout << "7. Display Failed Jobs\n";
        cout << "8. Calculate Total Pages\n";
        cout << "9. Display Statistics\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                q.submitPrintJob();
                break;

            case 2:
                q.processPrintJob();
                break;

            case 3:
                q.displayPendingJobs();
                break;

            case 4:
            {
                int id;
                cout << "Enter Job ID to cancel: ";
                cin >> id;
                q.cancelPrintJob(id);
                break;
            }

            case 5:
                q.simulatePrinterFailure(failedJobs);
                break;

            case 6:
                q.retryFailedJob(failedJobs);
                break;

            case 7:
                failedJobs.displayFailedJobs();
                break;

            case 8:
                cout << "Total Pending Pages: "
                     << q.calculateTotalPages() << endl;
                break;

            case 9:
                q.displayStatistics(failedJobs);
                break;

            case 0:
                cout << "Exiting the system. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}

