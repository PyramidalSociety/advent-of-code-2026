#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s;
int dist[50][97];
long long rez = 1;
vector<vector<string>> v;
queue<pair<int, int>> q;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int lee(vector<string>& mat) {
    int sum = 0;
    for(int i = 0; i < mat.size(); i++) {
        for(int j = 0; j < mat.back().size(); j++) {
            dist[i][j] = INT_MAX;
            if(mat[i][j] == 'S') {
                q.push(make_pair(i, j));
                dist[i][j] = 0;
            }
        }
    }
    int i, j, newi, newj;
    while(!q.empty()) {
        i = q.front().first;
        j = q.front().second;
        q.pop();
        for(int k = 0; k < 4; k++) {
            newi = i + dx[k];
            newj = j + dy[k];
            if(newi < 0 || newj < 0 || newi >= mat.size() || newj >= mat.back().size())
                continue;
            if(mat[newi][newj] == '#')
                continue;
            if(dist[i][j] + 1 < dist[newi][newj]) {
                dist[newi][newj] = dist[i][j] + 1;
                q.push(make_pair(newi, newj));
            }
        }
    }
    for(int i = 0; i < mat.size(); i++) {
        for(int j = 0; j < mat.back().size(); j++) {
            if(mat[i][j] == '@')
                sum += dist[i][j];
        }
    }
    return sum;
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
