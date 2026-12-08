#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s, dummy;
long long start, len, currlen, sz = -1;
int main() {
    in >> dummy >> s >> dummy >> dummy >> start >> dummy >> dummy >> len;
    start--;
    start += 100000000000000;
    start -= s.size();
    for(int i = 1;; i++) {
        start -= i;
        sz += 2;
        if(start < 0) {
            start += i;
            break;
        }
    }
    for(int i = 0;; i++) {
        if(s.size() >= sz)
            break;
        for(int j = 2 * i; j >= i; j--)
            s.push_back(s[j]);
    }
    for(int i = sz - 1 - start; i > sz - 1 - start - len; i--)
        cout << s[i];
}
