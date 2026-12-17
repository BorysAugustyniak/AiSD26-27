#include <iostream>

using namespace std;

struct PriorityQueue{
    int size = 0;
    int capacity = 0;
    int* tab = nullptr;

    void reduce_cap(){
        capacity /= 2;
        int* placeholder = new int[capacity];
        for (int i = 0; i < size; ++i){
            placeholder[i] = tab[i];
        }
        delete [] tab;
        tab = placeholder;
    }
    void increase_cap(){
        capacity *= 2;
        ++capacity;
        int* placeholder = new int[capacity];
        for (int i = 0; i < size; ++i){
            placeholder[i] = tab[i];
        }
        delete [] tab;
        tab = placeholder;
    }

    void heapify_down(int root){
        int left  = 2 * root + 1;
        int right = 2 * root + 2;
        int max_index = root;

        if (left < size && tab[left] > tab[max_index])   max_index = left;
        if (right < size && tab[right] > tab[max_index]) max_index = right;

        if (root != max_index){
            swap(tab[root], tab[max_index]);
            //teraz wartość z root jest w max_index
            heapify_down(max_index);
        }
    }

    void heapify_up(int root){
        int parent = (root - 1) / 2;
        while (root > 0 && tab[root] > tab[parent]){
            swap(tab[root], tab[parent]);
            root = parent;
            parent = (root - 1) / 2;
        }
    }


    int heap_maximum(){
        if (size <= 0) return INT_MIN;
        else return tab[0];
    }

    int heap_extract(){
        if (size <= 0) return INT_MIN;
        int max = tab[0];
        tab[0] = tab[size - 1];
        --size;
        if (2 * size <= capacity){
            reduce_cap();
        }
        heapify_down(0);
        return max;
    }

    void heap_increase_key(int index, int key){
        if (size <= 0) return;
        if (index >= size) return;
        if (tab[index] > key) return;
        tab[index] = key;
        heapify_up(index);
    }

    void heap_insert(int key){
        if (size == capacity){
            increase_cap();
        }
        size++;
        tab[size - 1] = 0;
        heap_increase_key(size - 1, key);
    }
};

int main(){
    int n, k;
    cin >> n;
    PriorityQueue queue;
    for (int i = 0; i < n; ++i){
        cin >> k;
        queue.heap_insert(k);
    }
    cout << queue.heap_maximum() << " " << queue.heap_extract() << endl;
    queue.heap_increase_key(2, 67);
    for (int i = 0; i < queue.size; ++i){
        cout << queue.tab[i] << " ";
    }
}