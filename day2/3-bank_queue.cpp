#include<bits/stdc++.h>
using namespace std;


class Queue
{
private:
    int front;
    int rear;
    int *arr;
    int count;
    int capacity;

public:
    Queue(int size){
        capacity=size;
        rear=-1;
        front=0;
        count=0;
        arr=new int[capacity];
    }

    bool isFull(){
        if(count>=capacity) return true;
        else return false;
    }
    bool isEmpty()
    {
        if(count==0) return true;
        else return false;
    }
    int get_size()
    {
        return count;
    }
    void enqueue(int value)
    {
        if(isFull())
        {
            cout<<"The queue is full "<<endl;
            return;
        }else{
            rear=(rear+1)%capacity;
            arr[rear]=value;
            count++;
        }
    }
    int dequeue()
    {
        if(isEmpty())
        {
            cout<<"The queue is Empty "<<endl;
            return -1;
        }else
        {
            int value=arr[front];
            front=(front+1)%capacity;
            count--;
            return value;
        }
    }

    ~Queue()
    {
        delete []arr;
    }
};

int arrivalInterval = 2;
int serviceTime = 4;

class Customer{
    private:
    int id;
    int arrival_Time;
    int service_Time;

    public:
    Customer(int i,int arrive,int service)
    {
        id=i;
        arrival_Time=arrive;
        service_Time=service;
    }
};

class Counter
{
private:
    Queue* q;
    int finish_time;
    bool busy;
    int currentCustomer;

public:
    Counter(int size)
    {
        q=new Queue(size);
        finish_time=0;
        busy=false;
    }

    void add_customer(int customer_id)
    {
        q->enqueue(customer_id);
    }
    int getQueueSize()
    {
        return q->get_size();
    }
    bool isbusy()
    {
        return busy;
    }

   void start_service(int cur_time) {
    if (!busy && !q->isEmpty()) {
        currentCustomer = q->dequeue();
        busy = true;
        finish_time = cur_time + serviceTime;

        cout << "Customer "<< currentCustomer<<" started service at minute"<< cur_time << endl;
    }
  }

   void update(int cur_time) {
    if (busy && cur_time >= finish_time) {
        cout << "Customer  " << currentCustomer<< " finished service at minute "<< cur_time << endl;
        busy = false;
    }

    if (!busy) {
        start_service(cur_time);
    }
}

    int getFinishTime()
    {
        return finish_time;
    }
    ~Counter(){
        delete q;
    }
};
int main() {
    vector<Counter*> counters;

    counters.push_back(new Counter(5));

    int customerId = 1;

    for (int t = 0; t <= 30; t++) {
        cout << "\nTime = " << t << endl;

        if (t > 0 && t % arrivalInterval == 0) {
            cout << "Customer " << customerId
                 << " arrived at minute " << t << endl;

            int chosenCounter = -1;

            for (int i = 0; i < counters.size(); i++) {
                if (counters[i]->getQueueSize() < 5) {
                    chosenCounter = i;
                    break;
                }
            }

            if (chosenCounter == -1) {
                counters.push_back(new Counter(5));
                chosenCounter = counters.size() - 1;

                cout << "New counter opened: "
                     << chosenCounter + 1 << endl;
            }

            counters[chosenCounter]->add_customer(customerId);
            customerId++;
        }

        for (int i = 0; i < counters.size(); i++) {
            counters[i]->update(t);
        }
    }

    cout << "\nTotal counters: " << counters.size() << endl;

    for (int i = 0; i < counters.size(); i++) {
        delete counters[i];
    }

    return 0;
}
