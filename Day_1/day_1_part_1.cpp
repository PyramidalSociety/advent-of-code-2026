#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
int x, frecv[1000], mx[3];
long long prod = 1;
int main() {
    while(in >> x)
        frecv[x]++;
    for(int i = 0; i < 1000; i++) {
        if(frecv[i] >= mx[0]) {
            mx[2] = mx[1];
            mx[1] = mx[0];
            mx[0] = frecv[i];
        } else if(frecv[i] >= mx[1]) {
            mx[2] = mx[1];
            mx[1] = frecv[i];
        } else if(frecv[i] >= mx[2])
            mx[2] = frecv[i];
    }
    for(int i = 0; i < 1000; i++) {
        if(frecv[i] == mx[0] || frecv[i] == mx[1] || frecv[i] == mx[2])
            prod *= i;
    }
    cout << prod;
}
