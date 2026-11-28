#include <iostream>
using namespace std;
#include <cstdlib>
#include <ctime>
#include <iomanip>

template <class T>
class List
{
private:
    int size;
    T *arr;
public:
    List(int n){
        size=n;
        arr=new T[size];
    }
    List(const List& l){
        size=l.size;
        arr=new T[size];
        arr=l.arr;

    }
    void generateNumb(){
        srand(time(NULL));
        for(int i=0;i<size;i++)
            arr[i]=rand()%100+1;

    }

    void append(T value){
        T *temp=new T[size+1];
        for(int i=0;i<size;i++)
            temp[i]=arr[i];

        temp[size]=value;

        delete []arr;
        arr=temp;
        size++;

    }


    void insertAtPos(T value,int pos){
         T *temp=new T[size+1];
         if(pos==-1 || pos>size) cout<<"invalid position "<<endl;

         for(int i=0;i<pos;i++)
            temp[i]=arr[i];

         temp[pos]=value;

        for(int i=pos;i<size;i++)
            temp[i+1]=arr[i];

        delete []arr;
        arr=temp;
        size++;
    }

    void removeItem(T value){

        for(int i=0;i<size;i++){
            if(arr[i]==value){
                for(int j=i;j<size;j++){
                    arr[j]=arr[j+1];
                }
                 size--;
                break;
            }
        }


    }

    T popItem(T value){
        int pos=-1;
        for(int i=0;i<size;i++)
        if(arr[i]==value){
                pos=i;
           for(int j=i;j<size;j++){
                    arr[j]=arr[j+1];
                }
                 size--;
                break;
        }
        return pos;
    }

    void clearAll(){
        delete []arr;
        size=0;
    }

    T findIndex(T value){
        int pos=-1;
        for(int i=0;i<size;i++)
        if(arr[i]==value){
            pos=i;
            break;
        }
        return pos;
    }

    T countAcc(T value){
        int c=0;
        for(int i=0;i<size;i++){
            if(arr[i]==value){
                c++;
            }
        }
        return c;
    }

    void reverseArr(){
        for(int i=0;i<size/2;i++){
            swap(arr[i],arr[size-i-1]);
        }
    }

    void PrintArr(){
        for(int i=0;i<size;i++)
            cout<<arr[i]<<" ";

            cout<<setw(25)<<"size of array now = "<<size<<endl;
    }

};
int main(){

    List <int> integer_list(5);
    integer_list.generateNumb();
    integer_list.PrintArr();

    integer_list.append(5);
    integer_list.PrintArr();

    integer_list.insertAtPos(75,2);
    integer_list.PrintArr();

    integer_list.removeItem(75);
    integer_list.PrintArr();

    if(integer_list.popItem(5)==-1) cout<<"the number not found " <<endl;
    else  integer_list.PrintArr();

    integer_list.insertAtPos(300,4);
    integer_list.PrintArr();


    if(integer_list.findIndex(300)==-1) cout<<"the number is not found "<<endl;
    else {
        cout<<"the index = "<<integer_list.findIndex(300)<<endl;
        integer_list.PrintArr();
    }

       integer_list.append(5);
       integer_list.append(300);
       integer_list.append(5);
       integer_list.PrintArr();

       if(integer_list.countAcc(5)==0) cout<<"the number not found "<<endl;
       else cout<<"the occurrences of the value = " <<integer_list.countAcc(5)<<endl;


       integer_list.reverseArr();
       integer_list.PrintArr();

    //integer_list.clearAll();
    //integer_list.PrintArr();



    return 0;
}
