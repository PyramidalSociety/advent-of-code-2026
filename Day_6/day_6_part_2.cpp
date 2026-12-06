#include <bits/stdc++.h>
#include <utility>
using namespace std;
ifstream in("input.txt");
string s;
int a, b;
vector<int> g[10000];
vector<vector<int>> dist(3, vector<int>(10000, INT_MAX));
set<int> st[3];
queue<int> q, q2;
vector<pair<int, int>> coord(10000, make_pair(INT_MIN, INT_MIN));
void bfs(int nr, int start, int end) {
    dist[nr][start] = 0;
    q.push(start);
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        for(auto nextNode : g[node]) {
            if(dist[nr][node] + 1 < dist[nr][nextNode]) {
                dist[nr][nextNode] = dist[nr][node] + 1;
                q.push(nextNode);
            }
        }
    }
    q.push(end);
    st[nr].insert(end);
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        for(auto nextNode : g[node]) {
            if(st[nr].count(nextNode))
                continue;
            if(dist[nr][nextNode] + 1 == dist[nr][node]) {
                q.push(nextNode);
                st[nr].insert(nextNode);
            }
        }
    }
}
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
    bfs(0, 1, 3);
    bfs(1, 2, 3);
    bfs(2, 1, 2);
    coord[1] = make_pair(47, 30);
    int curr = 1;
    bool found = 1;
    q.push(1);
    while(found) {
        found = 0;
        for(auto nextNode : g[curr]) {
            if(coord[nextNode] != make_pair(INT_MIN, INT_MIN))
                continue;
            if(st[0].count(nextNode) && st[2].count(nextNode) && !st[1].count(nextNode)) {
                found = 1;
                q.push(nextNode);
                coord[nextNode] = make_pair(coord[curr].first, coord[curr].second + 1);
                curr = nextNode;
                break;
            }
        }
    }
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        for(auto nextNode : g[node]) {
            if(coord[nextNode] != make_pair(INT_MIN, INT_MIN))
                continue;
            if(!st[1].count(nextNode) && st[2].count(nextNode)) {
                q.push(nextNode);
                coord[nextNode] = make_pair(coord[node].first - 1, coord[node].second);
            } else if(st[1].count(nextNode) && st[2].count(nextNode))
                q2.push(node);
        }
    }
    while(!q2.empty()) {
        int node = q2.front();
        q2.pop();
        for(auto nextNode : g[node]) {
            if(coord[nextNode] != make_pair(INT_MIN, INT_MIN))
                continue;
            if(st[2].count(nextNode) && st[1].count(nextNode)) {
                q2.push(nextNode);
                coord[nextNode] = make_pair(coord[node].first, coord[node].second + 1);
            }
        }
    }
    cout << coord[2026].first << ',' << coord[2026].second;
}
