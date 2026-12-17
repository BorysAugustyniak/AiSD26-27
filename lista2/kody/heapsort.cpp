#include <iostream>

using namespace std;

void heapify(int*& tab, int size, int root){
    int left  = 2 * root + 1;
    int right = 2 * root + 2;
    int max_index = root;

    if (left < size && tab[left] > tab[max_index])   max_index = left;
    if (right < size && tab[right] > tab[max_index]) max_index = right;

    if (root != max_index){
        swap(tab[root], tab[max_index]);
        //teraz wartość z root jest w max_index
        heapify(tab, size, max_index);
    }
}

void heapsort(int*& tab, int size){
    for (int index = (size - 2) / 2; index >= 0; --index){
        heapify(tab, size, index);
    }

    for (int index = size - 1; index >= 1; --index){
        swap(tab[index], tab[0]);
        heapify(tab, index, 0);
    }
}

//modyfikacja heapsorta
void heapify3(int*& tab, int size, int root){
    int left   = 3 * root + 1;
    int middle = 3 * root + 2;
    int right  = 3 * root + 3;
    int max_index  = root;

    if (left < size && tab[left] > tab[max_index])     max_index = left;
    if (middle < size && tab[middle] > tab[max_index]) max_index = middle;
    if (right < size && tab[right] > tab[max_index])   max_index = right;

    if (root != max_index){
        swap(tab[root], tab[max_index]);
        //teraz wartość z root jest w max_index
        heapify3(tab, size, max_index);
    }
}

void heapsort3(int*& tab, int size){
    for (int index = (size - 2) / 3; index >= 0; --index){
        heapify3(tab, size, index);
    }

    for (int index = size - 1; index >= 1; --index){
        swap(tab[index], tab[0]);
        heapify3(tab, index, 0);
    }
}

int main(){
    int n;
    cin >> n;
    int* tab = new int[n];
    for (int i = 0; i < n; ++i){
        cin >> tab[i];
    }

    //heapsort(tab, n);
    heapsort3(tab, n);

    for (int i = 0; i < n; ++i){
        cout << tab[i] << " ";
    }

    delete [] tab;
}