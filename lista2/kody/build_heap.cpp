#include <iostream>

using namespace std;

void heapify_down(int*& tab, int size, int root){
    int left  = 2 * root + 1;
    int right = 2 * root + 2;
    int max_index = root;

    if (left < size && tab[left] > tab[max_index])   max_index = left;
    if (right < size && tab[right] > tab[max_index]) max_index = right;

    if (root != max_index){
        swap(tab[root], tab[max_index]);
        //teraz wartość z root jest w max_index
        heapify_down(tab, size, max_index);
    }
}

void heapify_up(int*& tab, int root){
    int parent = (root - 1) / 2;
    while (root > 0 && tab[root] > tab[parent]){
        swap(tab[root], tab[parent]);
        root = parent;
        parent = (root - 1) / 2;
    }
}

void build_heap(int*& tab, int size){
    for (int index = (size - 2) / 2; index >= 0; --index){
        heapify_down(tab, size, index);
    }
}

int main(){
    int n;
    cin >> n;
    int* tab = new int[n];
    int* tab2 = new int[n];
    for (int i = 0; i < n; ++i){
        cin >> tab[i];
    }
    build_heap(tab, n);
    for (int i = 0; i < n; ++i){
        cin >> tab2[i];
        heapify_up(tab2, i);
    }
    for (int i = 0; i < n; ++i){
        cout << tab[i] << " ";
    }
    cout << endl;
    for (int i = 0; i < n; ++i){
        cout << tab2[i] << " ";
    }

    delete [] tab;
    delete [] tab2;
}