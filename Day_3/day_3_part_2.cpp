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
    for(int i = 1; i < n; i++) {
        for(int j = 1; j < m; j++) {
            if(v[i][j] == '.')
                continue;
            for(int len = 1; len <= i; len++) {
                for(int k1 = 0; k1 < len; k1++) {
                    int k2 = len - k1;
                    if(j - k2 < 0 || j + k1 >= m || j - k2 + k1 < 0 || j - k2 + k1 >= m)
                        continue;
                    if(v[i - k1][j - k2] == '#' && v[i - k2][j + k1] == '#' && v[i - len][j - k2 + k1] == '#')
                        cnt++;
                }
            }
        }
    }
    cout << cnt;
}
