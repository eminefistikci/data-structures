#include <stdio.h>
#include <stdlib.h>

int binarySearch(int arr[],int size,int target){
    int left=0;
    int right=size-1;

    while(left<=right){
        int mid = (left+right)/2;
        if(arr[mid] == target){
            return 1;
        }else if(arr[mid] < target){
            left=mid+1;
        }else{
            right=mid-1;
        }
    }
    return -1;
}

int main(){
    int arr[] = {2,5,7,12,16,23,38,56,72,91};
    int size = sizeof(arr)/sizeof(arr[0]);

    int target = 20;

    int result = binarySearch(arr,size,target);

    if(result!=-1){
        printf("bulundu\n");
    }else{
        printf("bulunamadı\n");
    }
}