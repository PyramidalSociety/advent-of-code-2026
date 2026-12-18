#include <bits/stdc++.h>
#include <queue>
#include <utility>
using namespace std;
ifstream in("input.txt");
string s;
char maze[128][20][20], v[20][20];
long long dist[19][19], dist1[19][19][4], inDist[128][4][4], newInDist[128][4][4];
queue<pair<int, int>> q;
set<char> letts;
priority_queue<pair<long long, tuple<int, int, int>>, vector<pair<long long, tuple<int, int, int>>>, greater<pair<long long, tuple<int, int, int>>>> pq;
int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, 1, 0, -1};
void resetDist() {
    for(int i = 0; i < 19; i++) {
        for(int j = 0; j < 19; j++) {
            dist[i][j] = LLONG_MAX;
            for(int k = 0; k < 4; k++)
                dist1[i][j][k] = LLONG_MAX;
        }
    }
}
bool isIn(int i, int j) {
    return (i >= 0 && j >= 0 && i < 19 && j < 19);
}
void bfs(int istart, int jstart) {
    resetDist();
    dist[istart][jstart] = 0;
    q.push(make_pair(istart, jstart));

    int i, j, newi, newj;
    while(!q.empty()) {
        i = q.front().first;
        j = q.front().second;
        q.pop();

        for(int k = 0; k < 4; k++) {
            newi = i + dx[k];
            newj = j + dy[k];

            if(!isIn(newi, newj) || v[newi][newj] == '#' || dist[i][j] + 1 >= dist[newi][newj])
                continue;

            dist[newi][newj] = dist[i][j] + 1;
            q.push(make_pair(newi, newj));
        }
    }
}
void dijkstra(char lit, int istart, int jstart, int starte) {
    resetDist();
    dist1[istart][jstart][starte] = 0;
    pq.push(make_pair(0, make_tuple(istart, jstart, starte)));

    while(!pq.empty()) {
        auto [i, j, e] = pq.top().second;
        pq.pop();
        int currLit = maze[(int)lit][i][j];

        for(int k = 0; k < 4; k++) {
            if(inDist[currLit][e][k] != LLONG_MAX && dist1[i][j][e] + inDist[currLit][e][k] < dist1[i][j][k]) {
                dist1[i][j][k] = dist1[i][j][e] + inDist[currLit][e][k];
                pq.push(make_pair(dist1[i][j][k], make_tuple(i, j, k)));
            }
        }

        int newi = i + dx[e];
        int newj = j + dy[e];

        if(!isIn(newi, newj) || dist1[i][j][e] + 1 >= dist1[newi][newj][(e + 2) % 4])
            continue;

        dist1[newi][newj][(e + 2) % 4] = dist1[i][j][e] + 1;
        pq.push(make_pair(dist1[newi][newj][(e + 2) % 4], make_tuple(newi, newj, (e + 2) % 4)));
    }
}
int main() {
    while(in >> s) {
        in >> s;
        char lit = s[1];
        letts.insert(lit);
        for(int i = 0; i < 19; i++)
            in >> maze[(int)lit][i];
        for(int i = 0; i < 19; i++)
            in >> v[i];

        bfs(0, 9);
        inDist[(int)lit][0][0] = dist[0][9];
        inDist[(int)lit][0][1] = dist[9][18];
        inDist[(int)lit][0][2] = dist[18][9];
        inDist[(int)lit][0][3] = dist[9][0];
        bfs(9, 18);
        inDist[(int)lit][1][0] = dist[0][9];
        inDist[(int)lit][1][1] = dist[9][18];
        inDist[(int)lit][1][2] = dist[18][9];
        inDist[(int)lit][1][3] = dist[9][0];
        bfs(18, 9);
        inDist[(int)lit][2][0] = dist[0][9];
        inDist[(int)lit][2][1] = dist[9][18];
        inDist[(int)lit][2][2] = dist[18][9];
        inDist[(int)lit][2][3] = dist[9][0];
        bfs(9, 0);
        inDist[(int)lit][3][0] = dist[0][9];
        inDist[(int)lit][3][1] = dist[9][18];
        inDist[(int)lit][3][2] = dist[18][9];
        inDist[(int)lit][3][3] = dist[9][0];
    }
    for(int _ = 0; _ < 9; _++) {
        for(auto lit : letts) {
            dijkstra(lit, 0, 9, 0);
            newInDist[(int)lit][0][0] = dist1[0][9][0];
            newInDist[(int)lit][0][1] = dist1[9][18][1];
            newInDist[(int)lit][0][2] = dist1[18][9][2];
            newInDist[(int)lit][0][3] = dist1[9][0][3];
            dijkstra(lit, 9, 18, 1);
            newInDist[(int)lit][1][0] = dist1[0][9][0];
            newInDist[(int)lit][1][1] = dist1[9][18][1];
            newInDist[(int)lit][1][2] = dist1[18][9][2];
            newInDist[(int)lit][1][3] = dist1[9][0][3];
            dijkstra(lit, 18, 9, 2);
            newInDist[(int)lit][2][0] = dist1[0][9][0];
            newInDist[(int)lit][2][1] = dist1[9][18][1];
            newInDist[(int)lit][2][2] = dist1[18][9][2];
            newInDist[(int)lit][2][3] = dist1[9][0][3];
            dijkstra(lit, 9, 0, 3);
            newInDist[(int)lit][3][0] = dist1[0][9][0];
            newInDist[(int)lit][3][1] = dist1[9][18][1];
            newInDist[(int)lit][3][2] = dist1[18][9][2];
            newInDist[(int)lit][3][3] = dist1[9][0][3];
        }
        swap(inDist, newInDist);
    }
    cout << inDist['T'][3][1];
}
