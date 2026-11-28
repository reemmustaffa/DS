#include <iostream>
#include <cmath>
using namespace std;

int jump_search(int arr[],int n,int value);
int main()
{

    int arr[]={2,4,6,8,10,12,14,16,20};
    int size=sizeof(arr)/sizeof(arr[0]);
    int value=10;

    int index=jump_search(arr,size,value);

    if(index!=-1) cout<<"the index of the "<<value<<" = "<<index<<endl;

    else cout<<"Element not found "<<endl;
    return 0;
}

int jump_search(int arr[],int n,int value){
    int step=sqrt(n);
    int prev=0;


    while(arr[min(step,n)-1]<value){
        prev=step;
        step+=sqrt(n);

        if(prev>=n) return -1;
    }

    while(arr[prev]<value){
        prev++;
        if(prev==min(step,n)) return -1;
    }
    if(arr[prev]==value) return prev;


    return -1;
}

