#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

long long int comparison = 0, assignment = 0;

void heapify(int*& tab, int size, int root){
    int left  = 2 * root + 1;
    int right = 2 * root + 2;
    int max_index = root;
    assignment += 3;

    comparison += 2;
    if (left < size && tab[left] > tab[max_index]){
        max_index = left;
        ++assignment;
    }
    comparison += 2;
    if (right < size && tab[right] > tab[max_index]){
        max_index = right;
        ++assignment;
    }

    comparison++;
    if (root != max_index){
        swap(tab[root], tab[max_index]);
        assignment += 3;
        //teraz wartość z root jest w max_index
        heapify(tab, size, max_index);
    }
}

void heapsort(int*& tab, int size){
    for (int index = (size - 2) / 2; index >= 0; --index){
        heapify(tab, size, index);
        ++assignment;
    }

    for (int index = size - 1; index >= 1; --index){
        swap(tab[index], tab[0]);
        assignment += 3;
        heapify(tab, index, 0);
        ++assignment;
    }
}

//modyfikacja heapsorta
void heapify3(int*& tab, int size, int root){
    int left   = 3 * root + 1;
    int middle = 3 * root + 2;
    int right  = 3 * root + 3;
    int max_index  = root;
    assignment += 4;

    comparison += 2;
    if (left < size && tab[left] > tab[max_index]){
        max_index = left;
        ++assignment;
    }    
    comparison += 2;
    if (middle < size && tab[middle] > tab[max_index]){
        max_index = middle;
        ++assignment;
    } 
    comparison += 2;
    if (right < size && tab[right] > tab[max_index]){
        max_index = right;
        ++assignment;
    }   

    ++comparison;
    if (root != max_index){
        swap(tab[root], tab[max_index]);
        assignment += 3;
        //teraz wartość z root jest w max_index
        heapify3(tab, size, max_index);
    }
}

void heapsort3(int*& tab, int size){
    for (int index = (size - 2) / 3; index >= 0; --index){
        heapify3(tab, size, index);
        ++assignment;
    }

    for (int index = size - 1; index >= 1; --index){
        swap(tab[index], tab[0]);
        assignment += 3;
        heapify3(tab, index, 0);
        ++assignment;
    }
}

int main(){
    srand(time(NULL));
    long long int comp = 0, assi = 0;
    int n;
    int k;
    cin >> n >> k;
    int* tab = new int[n];

    for (int test = 0; test < k; ++test){
        for (int i = 0; i < n; ++i){
            //cin >> tab[i];
            tab[i] = rand() % INT_MAX;
        }

        heapsort(tab, n);
        //heapsort3(tab, n);

        /*for (int i = 0; i < n; ++i){
            cout << tab[i] << " ";
        }*/

        comp += comparison;
        assi += assignment;
        comparison = 0;
        assignment = 0;
    }
    cout << comp / k << " " << assi / k;

    delete [] tab;
}