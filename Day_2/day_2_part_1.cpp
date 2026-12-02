#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s;
short pos[128];
int curr, tot;
int main() {
    pos['r'] = 0;
    pos['o'] = 1;
    pos['y'] = 2;
    pos['g'] = 3;
    pos['b'] = 4;
    pos['v'] = 5;
    in >> s;
    for(auto elem : s) {
        if(pos[(int)elem] <= curr)
            tot += 6 - curr + pos[(int)elem];
        else
            tot += pos[(int)elem] - curr;
        curr = pos[(int)elem];
    }
    cout << tot;
}
