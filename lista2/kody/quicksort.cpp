#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

//pomocny swap int-ów
void q_swap(int& i, int& j){
    int t = j;
    j = i;
    i = t;
};

//wcześniejsza implentacja

/*void quicksort(int*& tab, int left, int right){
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
    if (left < b)  quicksort(tab, left, b);
    if (a < right) quicksort(tab, a, right);
}*/

void quicksort(int*& tab, int left, int right){
    int a = left;
    int i = left;
    //pivot wybierany, right - left + 1 >= 1 czyli nie będzie dzielenia przez 0
    int x = left + rand()%(right - left + 1);
    //int x = left;
    q_swap(tab[x], tab[right]);
    x = right;

    while (i < right){
        if (tab[i] < tab[x]){
            q_swap(tab[i], tab[a]);
            ++a;
        }
        ++i;
    }
    q_swap(tab[a], tab[x]);
    if (left < a - 1)  quicksort(tab, left, a - 1);
    if (a + 1 < right) quicksort(tab, a + 1, right);
}

//modyfikacja quicksorta
void quicksort3(int*& tab, int left, int right){
    int a = left;
    int i = left;
    int b = right;
    //pivoty wybierane
    int x = left;
    int y = right;
    if (tab[x] > tab[y]){
        q_swap(tab[x], tab[y]);
    }
    while (i < b){
        if (tab[i] < tab[x]){
            a++;
            q_swap(tab[i], tab[a]);
        }
        else if (tab[i] >= tab[y]){
            b--;
            while (tab[b] >= tab[y] && i < b) b--;
            q_swap(tab[i], tab[b]);
            if (tab[i] < tab[x]){
                a++;
                q_swap(tab[i], tab[a]);
            }
        }
        i++;
    }
    q_swap(tab[x], tab[a]);
    q_swap(tab[y], tab[b]);
    if (left < a - 1)  quicksort3(tab, left, a - 1);
    if (a + 1 < b - 1) quicksort3(tab, a + 1, b - 1);
    if (b + 1 < right) quicksort3(tab, b + 1, right);
}

int main(){
    srand(time(NULL));
    int n;
    cin >> n;
    int* tab = new int[n];
    for (int i = 0; i < n; ++i){
        cin >> tab[i];
    }

    //quicksort(tab, 0, n - 1);
    quicksort3(tab, 0, n - 1);

    for (int i = 0; i < n; ++i){
        cout << tab[i] << " ";
    }

    delete [] tab;
}