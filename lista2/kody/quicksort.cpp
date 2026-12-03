#include <iostream>

using namespace std;

//pomocny swap int-ów
void q_swap(int& i, int& j){
    int t = j;
    j = i;
    i = t;
};

void quicksort(int*& tab, int left, int right){
    int a = left;
    int b = right;
    //pivot wybierany, right - left + 1 >= 1 czyli nie będzie dzielenia przez 0
    int x = tab[left + rand()%(right - left + 1)];

    while (a <= b){
        while (tab[a] < x) ++a;
        while (tab[b] > x) --b;
        if (a <= b){
            swap(tab[a], tab[b]);
            ++a;
            --b;
        }
    }
    if (left < b) quicksort(tab, left, b);
    if (a < right) quicksort(tab, a, right);
}

void quicksort1(int*& tab, int left, int right){
    int a = left;
    int b = left;
    //pivot wybierany, right - left + 1 >= 1 czyli nie będzie dzielenia przez 0
    int x = tab[left + rand()%(right - left + 1)];

    while (b < right){
        if (tab[b] < x){
            swap(tab[b], tab[a]);
        }
        ++b;
    }
}

void quicksort3(int*& tab, int left, int right){
    int a = left;
    int c = (left + right) / 2;
    int b = right;
    //pivoty wybierane
    int x = tab[left];
    int y = tab[right];
    if (x > y){
        swap(x, y);
    }
    
    //while ()
}

int main(){
    int n;
    cin >> n;
    int* tab = new int[n];
    for (int i = 0; i < n; ++i){
        cin >> tab[i];
    }

    quicksort(tab, 0, n - 1);

    for (int i = 0; i < n; ++i){
        cout << tab[i] << " ";
    }

    delete [] tab;
}