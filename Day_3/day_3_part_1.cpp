#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
int n, m, cnt;
vector<string> v;
string s;
int main() {
    while(in >> s) {
        v.push_back(s);
        n++;
    }
    m = v[0].size();
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(v[i][j] == '.')
                continue;
            for(int k = 1; k <= min(i, j); k++) {
                if(v[i - k][j] == '#' && v[i][j - k] == '#' && v[i - k][j - k] == '#')
                    cnt++;
            }
        }
    }
    cout << cnt;
}
