#include <iostream>
using namespace std;
#include <cstdlib>
#include <ctime>
#include <iomanip>

#define N 100

void generate_numbers(int arr[]);
void print_numbers(int arr[]);
void selection_sort(int arr[]);
void bubble_sort(int arr[]);
void insertion_sort(int arr[]);
void merge_sort(int arr[]);
void sort_merge(int arr[], int l, int r);
void merge(int arr[], int l, int m, int r);
void quick_sort(int arr[]);
int partition(int arr[],int l,int r);
void quickSort(int arr[],int l,int r);

int main()
{
    srand(time(NULL));

    int arr1[N];
    int arr2[N];
    int arr3[N];
    int arr4[N];
    int arr5[N];

    generate_numbers(arr1);
    generate_numbers(arr2);
    generate_numbers(arr3);
    generate_numbers(arr4);
    generate_numbers(arr5);

    int *arrays[5]={arr1,arr2,arr3,arr4,arr5};

    //selection
    double total_time_selection = 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 10000; i++) {
        selection_sort(arrays[j]);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 10000;

    total_time_selection += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using selection sort : "
     << total_time_selection / 5 << " milliseconds" << endl;


     //bubble
    double total_time_bubble= 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 100000; i++) {
        bubble_sort(arrays[j]);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 10000;

    total_time_bubble += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using  bubble sort : "
     << total_time_bubble / 5 << " milliseconds" << endl;


     //insertion
    double total_time_insertion= 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 100000; i++) {
        insertion_sort(arrays[j]);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 10000;

    total_time_insertion += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using  insertion sort : "
     << total_time_insertion / 5 << " milliseconds" << endl;

      //merge
    double total_time_merge= 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 100000; i++) {
        merge_sort(arrays[j]);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 10000;

    total_time_merge += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using merge sort: "
     << total_time_merge / 5 << " milliseconds" << endl;

      //quick
    double total_time_quick= 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 100000; i++) {
        quick_sort(arrays[j]);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 10000;

    total_time_quick += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using quick sort : "
     << total_time_quick / 5 << " milliseconds" << endl;



    return 0;
}

void generate_numbers(int arr[]){
    for(int i=0;i<N;i++){
        arr[i]=rand()%100+1;
    }
}

void print_numbers(int arr[]){
     for(int i=0;i<N;i++){
        cout<<arr[i]<<endl;
    }
    cout<<"=============="<<endl;
}

void selection_sort(int arr[]){
    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){
            if(arr[i]>arr[j]){
                swap(arr[i],arr[j]);
            }
        }
    }
}


void bubble_sort(int arr[]){
    bool swapped;

    do{
        swapped=false;
        for(int i=0;i<N-1;i++){
            if(arr[i]>arr[i+1]){
                swap(arr[i],arr[i+1]);
                swapped=true;
            }
        }

    }while(swapped);
}


void insertion_sort(int arr[]){
    int j;
    for(int i=1;i<N;i++){
        int key=arr[i];
        j=i-1;

        while(j>=0 && arr[j]>key){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=key;
    }
}



void merge_sort(int arr[]){

    sort_merge(arr,0,N-1);

}
void merge(int arr[],int l,int m,int r){
        int n1=m-l+1;
        int n2=r-m;

        int L[n1] ,R[n2];
        for(int i=0;i<n1;i++){
            L[i]=arr[l+i];
        }
        for(int j=0;j<n2;j++){
            R[j]=arr[m+1+j];
        }
        int i=0,j=0,k=l;

        while(i<n1 && j<n2){
            if(L[i]<=R[j]){
                arr[k]=L[i];
                i++;
            }else{
                arr[k]=R[j];
                j++;
            }
            k++;
        }
        while(i<n1) {
            arr[k]=L[i];
            i++;
            k++;
        }
        while(j<n2){
            arr[k]=R[j];
            j++;
            k++;
        }
}


void sort_merge(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = (l + r) / 2;

        sort_merge(arr, l, m);
        sort_merge(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}


void quick_sort(int arr[]){
    quickSort(arr,0,N-1);
}
int partition(int arr[],int l,int r){
    int p=arr[r];
    int i=l-1;

    for(int j=l;j<r;j++){
        if(arr[j]<=p){
                i++;
            swap(arr[i],arr[j]);
        }
    }
    swap(arr[i+1],arr[r]);
    return i+1;
}

void quickSort(int arr[],int l,int r){
    if(l<r){
        int p=partition(arr,l,r);
        quickSort(arr,l,p-1);
        quickSort(arr,p+1,r);
    }
}
