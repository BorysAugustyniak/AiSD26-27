#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

long long int comparison = 0, assignment = 0;

//pomocny swap int-ów
void q_swap(int& i, int& j){
    int t = j;
    j = i;
    i = t;
    assignment += 3;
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
    assignment += 4;

    ++comparison;
    while (i < right){
        ++comparison;
        if (tab[i] < tab[x]){
            q_swap(tab[i], tab[a]);
            ++a;
            ++assignment;
        }
        ++i;
        ++assignment;
        ++comparison;
    }
    q_swap(tab[a], tab[x]);
    ++comparison;
    if (left < a - 1)  quicksort(tab, left, a - 1);
    ++comparison;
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
    assignment += 5;
    ++comparison;
    if (tab[x] > tab[y]){
        q_swap(tab[x], tab[y]);
    }
    ++comparison;
    while (i < b){
        comparison += 2;
        if (tab[i] < tab[x]){
            ++assignment;
            a++;
            q_swap(tab[i], tab[a]);
        }
        else if (tab[i] >= tab[y]){
            ++assignment;
            b--;
            comparison += 2;
            while (tab[b] >= tab[y] && i < b){
                b--;
                ++assignment;
            }
            q_swap(tab[i], tab[b]);
            ++comparison;
            if (tab[i] < tab[x]){
                ++assignment;
                a++;
                q_swap(tab[i], tab[a]);
            }
        }
        i++;
        ++assignment;
        ++comparison;
    }
    q_swap(tab[x], tab[a]);
    q_swap(tab[y], tab[b]);
    ++comparison;
    if (left < a - 1)  quicksort3(tab, left, a - 1);
    ++comparison;
    if (a + 1 < b - 1) quicksort3(tab, a + 1, b - 1);
    ++comparison;
    if (b + 1 < right) quicksort3(tab, b + 1, right);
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

        //quicksort(tab, 0, n - 1);
        quicksort3(tab, 0, n - 1);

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