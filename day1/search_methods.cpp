#include <iostream>
using namespace std;
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <cmath>

#define N 100

void generate_numbers(int arr[]);
int linear_search(int arr[],int value);
void sort_array(int arr[]);
int binary_search(int arr[],int value);
int jump_search(int arr[],int value);

int main()
{
    int target;
    cout<<"enter the number you search for : ";
    cin>>target;

    srand(time(NULL));

    int arr1[N];
    int arr2[N];
    int arr3[N];
    int arr4[N];
    int arr5[N];

    int arr1_sorted[N];
    int arr2_sorted[N];
    int arr3_sorted[N];
    int arr4_sorted[N];
    int arr5_sorted[N];

    generate_numbers(arr1);
    generate_numbers(arr2);
    generate_numbers(arr3);
    generate_numbers(arr4);
    generate_numbers(arr5);

    for(int i=0;i<N;i++){
        arr1_sorted[i]=arr1[i];
        arr2_sorted[i]=arr2[i];
        arr3_sorted[i]=arr3[i];
        arr4_sorted[i]=arr4[i];
        arr5_sorted[i]=arr5[i];
    }
    sort_array(arr1_sorted);
    sort_array(arr2_sorted);
    sort_array(arr3_sorted);
    sort_array(arr4_sorted);
    sort_array(arr5_sorted);

    int *arrays[5]={arr1,arr2,arr3,arr4,arr5};
    int *sorted_arrays[5]={arr1_sorted,arr2_sorted,arr3_sorted,arr4_sorted,arr5_sorted};

    //linear
    double total_time_linear = 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 100000; i++) {
        result = linear_search(arrays[j], target);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 100000;

    total_time_linear += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using linear search: "
     << total_time_linear / 5 << " milliseconds" << endl;


     //binary
     double total_time_binary = 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 100000; i++) {
        result = binary_search(sorted_arrays[j], target);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 100000;

    total_time_binary += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using binary search: "
     << total_time_binary / 5 << " milliseconds" << endl;



      //jump
     double total_time_jump = 0;

 for (int j = 0; j < 5; j++) {
    clock_t start = clock();

    int result = -1;

    for (int i = 0; i < 100000; i++) {
        result = jump_search(sorted_arrays[j], target);
    }

    clock_t end = clock();

    double elapsed_ms =
        double(end - start) * 1000 / CLOCKS_PER_SEC;

    double average_ms = elapsed_ms / 100000;

    total_time_jump += average_ms;
}
    cout << fixed << setprecision(8);
    cout << "Average of 5 arrays using jump search: "
     << total_time_jump / 5 << " milliseconds" << endl;


    return 0;
}


void generate_numbers(int arr[]){

    for(int i=0;i<N;i++){
        arr[i]=rand()%100+1;
    }
}

void sort_array(int arr[]){
      for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){
            if(arr[i]>arr[j]){
                swap(arr[i],arr[j]);
            }
        }
    }
}

int linear_search(int arr[],int value){
    int pos=-1;

    for(int i=0;i<N;i++){
        if(arr[i]==value){
                pos=i;
                break;
        }
    }
    return pos;
}

int binary_search(int arr[],int value){

    int left=0;
    int right=N-1;
    int mid;
    while(left<=right){
        mid=(left+right)/2;

        if(arr[mid]==value)  return 1;
        else if(arr[mid]<value) left=mid+1;
        else right=mid-1;

    }

    return -1;

}

int jump_search(int arr[],int value){
    int step=sqrt(N);
    int prev=0;

    while(arr[min(step,N)-1]<value){
        prev=step;
        step+=sqrt(N);

        if(prev>=N) return -1;
    }

    while(arr[prev]<value){
        prev++;
        if(prev==min(N,step)) return -1;
    }

    if(arr[prev]==value) return prev;

    return -1;
}
