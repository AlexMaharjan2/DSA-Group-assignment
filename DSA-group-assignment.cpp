#include<iostream>
#include<cstdlib>
#include<ctime>
#include<utility>
#include<chrono>

using namespace std;

void selection(int arr[], int n){
    for(int i = 0 ; i < n-1; i++){
        int min_idx = i;
        for(int j = i+1; j<n; j++){
            if(arr[j]<arr[min_idx]){
                min_idx = j;
            }
       }
       swap(arr[i],arr[min_idx]);
    }
}

int partition(int arr[], int low, int high){
    int pivot = arr[high];
    int i = low - 1;
    for(int j = low; j< high ;j++){
        if(arr[j]<=pivot){
            i++;
            swap(arr[i],arr[j]);
        }
    }
    swap(arr[i+1], arr[high]);
    return i+1;
}

void quickSort(int arr[],int low, int high){
    if(low < high){
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

void merge(int arr[], int low, int mid, int high){
    int n1 = mid - low + 1;
    int n2 = high - mid;

    int left[n1], right[n2];
    
    for(int i = 0; i<n1; i++){
        left[i] = arr[low+i];
    }

    for(int j = 0; j<n2; j++){
        right[j] = arr[mid+1+j];
    }

    int i= 0;
    int j= 0;
    int k= low;
    while(i<n1 && j<n2){
        if(left[i]<=right[j]){
            arr[k]=left[i];
            i++;
        }else{
            arr[k]=right[j];
            j++;
        }
        k++;
    }

    while(i<n1){
        arr[k++] = left[i++];
    }
    while(j<n2){
        arr[k++]=right[j++];
    }
}

void mergeSort(int arr[], int low, int high){
    if(low<high){
        int mid = (low+high)/2;
        mergeSort(arr,low,mid);
        mergeSort(arr,mid+1,high);
        merge(arr,low,mid,high);
    }
}

int binarySearch(int arr[],int low, int high, int target){
    if(low>high){
        return -1;
    }

    int mid= (low+high)/2;

    if(arr[mid] == target){
        return mid;
    }else if(target < arr[mid]){
        return binarySearch(arr,low,mid-1,target);
    }else{
        return binarySearch(arr,mid+1,high,target);
    }
}

bool isSorted(int arr[], int size){
    for(int i = 0; i < size-1; i++){
        if(arr[i] > arr[i+1]){
            return false;
        }
    }
    return true;
}

void binary(int arr[], int size,int target){
    if(isSorted(arr, size)){
    int result = binarySearch(arr, 0, size-1, target);
    if(result == -1){
        cout << "Not found!";
    }else{
        cout << "Found at index: " << result;
    }
    }else{
        cout << "Array is not sorted! Please sort first.\n";
    }
}

int interpolationSearch(int arr[],int low, int high, int target){
    if(low>high){
        return -1;
    }

    if(target < arr[low] || target > arr[high]){
        return -1;
    }

    int pos = low + ((target - arr[low]) * (high - low)) / (arr[high] - arr[low]);

    if(arr[pos] == target){
        return pos;
    }else if(target < arr[pos]){
        return interpolationSearch(arr,low,pos-1,target);
    }else{
        return interpolationSearch(arr,pos+1,high,target);
    }
}

void interpolation(int arr[], int size,int target){
    if(isSorted(arr, size)){
    int result = interpolationSearch(arr, 0, size-1, target);
    if(result == -1){
        cout << "Not found!";
    }else{
        cout << "Found at index: " << result;
    }
    }else{
        cout << "Array is not sorted! Please sort first.\n";
    }
}

void menu(){
    cout<<"\n\n===================== Menu =====================\n\n";
    cout<<"1. Generate 10000 random numbers\n";
    cout<<"2. Display all records\n";
    cout<<"3. Sort records\n";
    cout<<"4. Search for number\n";
    cout<<"5. Exit\n";
}

void sorts(){
    cout<<"\n\n============Select Sorting Algorithm============\n\n";
    cout<<"1. Selection Sort\n";
    cout<<"2. Quick Sort\n";
    cout<<"3. Merge Sort\n";
    cout<<"4. Exit\n";
}

void search(){
    cout<<"\n\n===========Select Searching Algorithm===========\n\n";
    cout<<"1. Binary search\n";
    cout<<"2. Interpolation search\n";
    cout<<"3. Exit\n";
}

void printArray(int arr[], int size){
    for(int i = 0; i < size; i++){
        cout<<arr[i]<<"\t";
    }
    cout<<endl;
}

void generateRandom(int arr[], int size){
    srand(static_cast<unsigned int>(time(nullptr)));
    for(int i = 0; i < size; i++){
        arr[i] = (rand()%100000)+1;
    }
}

int main(){
    const int size = 10000;
    int arr[size];
    int n = 0;
    int m=0;
    int o=0;
    int target;
    do{
        menu();
        cin>>n;
        switch (n)
        {
        case 1:
            generateRandom(arr,size);
            cout<<"Random number generated!!!!\n";
            break;;
        case 2 :
            cout<<"Records are:\n";
            printArray(arr,size);
            break;
        case 3:
            do
            {
                sorts();
                cin>>m;
                switch (m)
                {
                case 1:{
                    auto start = chrono::high_resolution_clock::now();
                    selection(arr,size);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start);
                    cout<<"Records sorted using Selection sort!\n";
                    cout << "Time taken: " << duration.count() << " nanoseconds\n";
                    break;
                }
                case 2:{
                    auto start = chrono::high_resolution_clock::now();
                    quickSort(arr,0,size-1);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start);
                    cout<<"Records sorted using Quick sort!\n";
                    cout << "Time taken: " << duration.count() << " nanoseconds\n";
                    break;
                }
                case 3:{
                    auto start = chrono::high_resolution_clock::now();
                    mergeSort(arr,0,size-1);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start);
                    cout<<"Records sorted using Merge sort!\n";
                    cout << "Time taken: " << duration.count() << " nanoseconds\n";
                    break;
                }
                case 4:
                    break;
                default:
                    cout<<"INVALID INPUT!!!!\n";
                    break;
                }
            } while (m!=4);
            break;
        case 4:
            do
            {
                search();
                cin>>o;
                
                switch (o)
                {
                case 1:{
                    cout<<"Enter the number you want to search: ";
                    cin>>target;
                    auto start = chrono::high_resolution_clock::now();
                    binary(arr,size,target);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start);
                    cout << "\nTime taken: " << duration.count() << " nanoseconds\n";
                    break;
                }
                case 2:{
                    cout<<"Enter the number you want to search: ";
                    cin>>target;
                    auto start = chrono::high_resolution_clock::now();
                    interpolation(arr,size,target);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start);
                    cout << "\nTime taken: " << duration.count() << " nanoseconds\n";
                    break;
                }
                case 3:
                    break;
                default:
                    break;
                }
            } while (o!=3);
        case 5:
            break;
        default:
            cout<<"INVALID INPUT!!!!!!\n";
            break;
        }
    } while (n!=5);

    return 0;
}