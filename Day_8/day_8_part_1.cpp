#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s, dummy;
int start, len, currlen;
int main() {
    in >> dummy >> s >> dummy >> dummy >> start >> dummy >> dummy >> len;
    start--;
    for(int i = 0;; i++) {
        if(s.size() >= start + len - 1)
            break;
        for(int j = 2 * i; j >= i; j--)
            s.push_back(s[j]);
    }
    for(int i = start; i < start + len; i++)
        cout << s[i];
}
