#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

long long int comparison = 0, assignment = 0;

void heapify_down(int*& tab, int size, int root){
    int left  = 2 * root + 1;
    int right = 2 * root + 2;
    int max_index = root;
    assignment += 3;

    ++comparison;
    if (left < size && tab[left] > tab[max_index]){
        ++assignment;
        max_index = left;
    }
    ++comparison;
    if (right < size && tab[right] > tab[max_index]){
        ++assignment;
        max_index = right;
    }

    ++comparison;
    if (root != max_index){
        swap(tab[root], tab[max_index]);
        assignment += 3;
        //teraz wartość z root jest w max_index
        heapify_down(tab, size, max_index);
    }
}

void heapify_up(int*& tab, int root){
    int parent = (root - 1) / 2;
    ++assignment;
    comparison += 2;
    while (root > 0 && tab[root] > tab[parent]){
        swap(tab[root], tab[parent]);
        root = parent;
        parent = (root - 1) / 2;
        assignment += 5;
        comparison += 2;
    }
}

void build_heap(int*& tab, int size){
    for (int index = (size - 2) / 2; index >= 0; --index){
        heapify_down(tab, size, index);
    }
}

int main(){
    srand(time(NULL));
    long long int comp = 0, assi = 0;
    long long int comp2 = 0, assi2 = 0;
    int n;
    int k;
    cin >> n >> k;
    int* tab = new int[n];
    int* tab2 = new int[n];

    for (int test = 0; test < k; ++test){
        for (int i = 0; i < n; ++i){
            tab[i] = rand() % INT_MAX;
        }
        build_heap(tab, n);
        comp += comparison;
        assi += assignment;
        comparison = 0;
        assignment = 0;
        for (int i = 0; i < n; ++i){
            tab2[i] = rand() % INT_MAX;
            heapify_up(tab2, i);
        }
        comp2 += comparison;
        assi2 += assignment;
        comparison = 0;
        assignment = 0;
    }
    cout << comp / k << " " << assi / k;
    cout << endl;
    cout << comp2 / k << " " << assi2 / k;

    delete [] tab;
    delete [] tab2;
}