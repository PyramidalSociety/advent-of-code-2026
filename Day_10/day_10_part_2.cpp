#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s;
long long rez = 1;
vector<vector<string>> v;
map<vector<pair<int, int>>, int> dist;
queue<vector<pair<int, int>>> q;
vector<pair<int, int>> strt, fin, curr, nxt;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int lee(vector<string>& mat) {
    dist.clear();
    while(!q.empty())
        q.pop();
    strt.clear();
    fin.clear();
    for(int i = 0; i < mat.size(); i++) {
        for(int j = 0; j < mat.back().size(); j++) {
            if(mat[i][j] == '@')
                strt.push_back(make_pair(i, j));
            if(mat[i][j] == 'S')
                fin.push_back(make_pair(i, j));
        }
    }
    dist[strt] = 0;
    q.push(strt);
    int newi, newj;
    while(!q.empty() && !dist.count(fin)) {
        curr = q.front();
        q.pop();
        for(int k = 0; k < 4; k++) {
            nxt = curr;
            for(int i = 0; i < curr.size(); i++) {
                newi = curr[i].first + dx[k];
                newj = curr[i].second + dy[k];
                if(mat[newi][newj] != '#')
                    nxt[i] = make_pair(newi, newj);
            }
            if(!dist.count(nxt)) {
                dist[nxt] = dist[curr] + 1;
                q.push(nxt);
            }
        }
    }
    return dist[fin];
}
int main() {
    v.push_back(vector<string>());
    while(getline(in, s)) {
        if(s == "") {
            v.push_back(vector<string>());
            continue;
        }
        v.back().push_back(s);
    }
    for(int i = 0; i < v.size(); i++)
        rez *= lee(v[i]);
    cout << rez;
}
