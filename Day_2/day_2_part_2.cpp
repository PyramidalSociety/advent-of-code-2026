#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s, order = "rvbgyo";
short pos[128], frecv[128];
int curr, tot, ind;
int main() {
    pos['r'] = 0;
    pos['o'] = 1;
    pos['y'] = 2;
    pos['g'] = 3;
    pos['b'] = 4;
    pos['v'] = 5;
    in >> s;
    for(auto elem : s)
        frecv[(int)elem]++;
    for(auto elem : order) {
        while(frecv[(int)elem]--) {
            s[ind] = elem;
            ind++;
        }
    }
    for(auto elem : s) {
        if(pos[(int)elem] <= curr)
            tot += 6 - curr + pos[(int)elem];
        else
            tot += pos[(int)elem] - curr;
        curr = pos[(int)elem];
    }
    cout << tot;
}
