#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s, ss, aux;
int len;
bool valid;
int solve() {
    len = s.size();
    for(int rep = 1; rep <= len; rep++) {
        ss = s;
        valid = true;
        for(int i = rep; i < len; i++) {
            if(ss[i] == '?') {
                ss[i] = ss[i - rep];
                continue;
            }
            if(!(ss[i] == ss[i - rep] || ss[i - rep] == '?')) {
                valid = false;
                break;
            }
        }
        if(valid)
            return rep;
    }
    return len;
}
int main() {
    long long sum = 0;
    while(in >> aux)
        s += aux;
    sum += solve();
    cout << sum;
}
