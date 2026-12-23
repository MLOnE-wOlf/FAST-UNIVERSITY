#include<iostream>
using namespace std;

// void print(int n){
//     if(n==4){
//         cout<<n;
//         return;
//     }

//     cout<<n<<" ";
//     print(n+1);
// }



// int sum(int n){
//     if(n==1){
//         return 1;
//     }

//     return n+ sum(n-1);


// }


bool isSorted(int arr[], int n){
    if (n==0 || n==1){
        
        return true;
    }

    return arr[n-1] >= arr[n-2] && isSorted(arr, n-1);

}

int main(){
    int n=5;
    int arr[]={1,2,3,4,5};

    cout<<isSorted(arr, n);



    return 0;

}