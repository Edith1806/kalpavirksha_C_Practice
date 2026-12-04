#include<stdio.h>
#include<stdbool.h>

void bubbleSort(int arr[], int n)
{
    for(int i = 0; i < n; i++)
    {
        bool swap = false;
        for(int j = 1; j < n - i; j++)
        {
            if(arr[j] < arr[j - 1])
            {
                int temp = arr[j];
                arr[j] = arr[j - 1];
                arr[j - 1] = temp;
                swap = true;
            }
        }
        if(!swap)
            break;
    }
}

void selectionSort(int arr[], int n)
{
    for(int i = 0; i < n; i++)
    {
        int min_idx = i;
        for(int j = i + 1; j < n; j++)
        {
            if(arr[j] < arr[min_idx])
                min_idx = j;
        }
        if(min_idx != i)
        {
        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
        }
    }
}

void insertionSort(int arr[], int n)
{
    for(int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int low, int mid, int high)
{
    int temp[high - low + 1];
    int i = low, j = mid + 1, k = 0;
    while(i <= mid && j <= high)
    {
        if(arr[i] <= arr[j])
        {
            temp[k++] = arr[i++];
        }
        else{
            temp[k++] = arr[j++];
        }
    }

    while(i <= mid){
        temp[k++] = arr[i];
        i++;
    }

    while(j <= high)
    {
        temp[k++] = arr[j];
        j++;
    }

    for(int i = low; i <= high; i++)
    {
        arr[i] = temp[i - low];
    }
}

void mergeSort(int arr[], int low, int high)
{
    if(low >= high)
        return;

    int mid = low + (high - low) / 2; 
    mergeSort(arr, low, mid);
    mergeSort(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

/*int partition(int arr[], int low, int high)
{
    int pivot = low;
    int i = low;
    int j = high;
    while(i < j)
    {
        while(arr[i] <= arr[pivot])
            i++;
        while(arr[j] > arr[pivot])
            j--;
        
        if(i < j)
        {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int t = arr[j];
    arr[j] = arr[pivot];
    arr[pivot] = t;
    return j;
}*/

int partition(int arr[], int low, int high)
{
    int pivot = arr[low];

    int i = low + 1;
    int j = high;

    while(i <= j)
    {
        while(i <= high && arr[i] <= pivot)
            i++;

        while(j > low && arr[j] > pivot)
            j--;

        if(i < j)
        {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[low];
    arr[low] = arr[j];
    arr[j] = temp;

    return j;
}

void quickSort(int arr[], int low, int high)
{
    if(low >= high)
        return;
    
    int p_idx = partition(arr, low, high);
    quickSort(arr,low,p_idx-1);
    quickSort(arr,p_idx + 1, high);
}


void heapify(int a[], int n, int i)
{
    int largest = i;

    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if(left < n && a[left] > a[largest])
            largest = left;
    if(right < n && a[right] > a[largest])
          largest = right;
    
    if(largest != i)
    {
        int temp = a[i];
        a[i] = a[largest];
        a[largest] = temp;

        heapify(a, n, largest);
    }
}

void maxHeapSort(int a[], int n)
{
    for(int i = (n/2) - 1; i >= 0; i--)
    {
        heapify(a, n, i);
    }

    for(int i = n - 1; i > 0; i--)
    {
        int temp = a[i];
        a[i] = a[0];
        a[0] = temp;

        heapify(a, i, 0);
    }
}

void countSort(int arr[], int n)
{
    int max = arr[0];
    for(int i = 1; i < n; i++)
    {
        max = arr[i] > max ? arr[i] : max;
    }
    int *freq = calloc(max + 1, sizeof(*freq));
    for(int i = 0; i < n; i++)
        freq[arr[i]]++;
    
    for(int i = 1; i <= max; i++)
        freq[i] = freq[i] + freq[i - 1];
    
    int *out = malloc(n * sizeof(*out));
    for(int i = n - 1; i >= 0; i--)
    {
        out[--freq[arr[i]]] = arr[i];
    }

    for(int i = 0; i < n; i++)
        arr[i] = out[i];
    
    free(freq);
    free(out);
}


void countDigit(int arr[], int n, int exp)
{
    int freq[10] = {0};
    for(int i = 0; i < n; i++)
        freq[(arr[i] / exp) % 10]++;
    
    for(int i = 1; i < 10; i++)
        freq[i] = freq[i] + freq[i - 1];
    
    int *out = malloc(n * sizeof(*out));
    for(int i = n - 1; i >= 0; i--)
    {
        out[--freq[(arr[i] / exp) % 10]] = arr[i];
    }

    for(int i = 0; i < n; i++)
        arr[i] = out[i];
    
    free(out);
}

void radix_sort(int arr[], int n)
{
    int max = arr[0];
    for(int i = 1; i < n; i++)
    {
        max = arr[i] > max ? arr[i] : max;
    }

    for(int exp = 1; max / exp > 0; exp *= 10)
    {
        countDigit(arr,n,exp);
    }
}

/*void countDigit(int arr[], int n, int exp)
{
    int freq[10] = {0};

    for(int i = 0; i < n; i++)
        freq[(arr[i] / exp) % 10]++;

    for(int i = 1; i < 10; i++)
        freq[i] += freq[i - 1];

    int *out = malloc((size_t)n * sizeof(*out));

    if(out == NULL)
        return;

    for(int i = n - 1; i >= 0; i--)
        out[--freq[(arr[i] / exp) % 10]] = arr[i];

    for(int i = 0; i < n; i++)
        arr[i] = out[i];

    free(out);
}

void radix_sort(int arr[], int n)
{
    if(arr == NULL || n <= 0)
        return;

    int max = arr[0];

    for(int i = 1; i < n; i++)
        max = arr[i] > max ? arr[i] : max;

    if(max < 0)
        return; // This implementation supports non-negative integers.

    for(int exp = 1; max / exp > 0;)
    {
        countDigit(arr, n, exp);

        if(exp > max / 10)
            break;

        exp *= 10;
    }
}*/

