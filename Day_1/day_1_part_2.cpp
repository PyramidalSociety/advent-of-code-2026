#include <bits/stdc++.h>
#include <climits>
using namespace std;
ifstream in("input.txt");
int x, frecv[1000], mn[3] = {INT_MAX, INT_MAX, INT_MAX};
long long prod = 1;
int main() {
    while(in >> x)
        frecv[x]++;
    for(int i = 0; i < 1000; i++) {
        if(frecv[i] == 0)
            continue;
        if(frecv[i] <= mn[0]) {
            mn[2] = mn[1];
            mn[1] = mn[0];
            mn[0] = frecv[i];
        } else if(frecv[i] <= mn[1]) {
            mn[2] = mn[1];
            mn[1] = frecv[i];
        } else if(frecv[i] <= mn[2])
            mn[2] = frecv[i];
    }
    for(int i = 0; i < 1000; i++) {
        if(frecv[i] == mn[0] || frecv[i] == mn[1] || frecv[i] == mn[2])
            prod *= i;
    }
    cout << prod;
}
