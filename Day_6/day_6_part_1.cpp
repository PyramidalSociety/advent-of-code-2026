#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
string s;
int mx = INT_MIN, a, b, rez;
vector<int> g[10000], dist(10000, INT_MAX);
queue<int> q;
int main() {
    while(in >> s) {
        a = b = 0;
        for(auto elem : s) {
            if(elem == '-') {
                a = b;
                b = 0;
                continue;
            }
            if(elem == ',') {
                g[a].push_back(b);
                g[b].push_back(a);
                b = 0;
                continue;
            }
            b = b * 10 + elem - '0';
        }
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for(int i = 0; i < 10000; i++) {
        if(g[i].size() == 2) {
            dist[i] = 0;
            q.push(i);
        }
    }
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        mx = max(mx, dist[node]);
        if(mx == dist[node])
            rez = node;
        for(auto nextNode : g[node]) {
            if(dist[node] + 1 < dist[nextNode]) {
                dist[nextNode] = dist[node] + 1;
                q.push(nextNode);
            }
        }
    }
    cout << rez;
}
