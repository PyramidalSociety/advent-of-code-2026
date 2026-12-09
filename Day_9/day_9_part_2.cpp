#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
class Token {
public:
    short u = -1, d = -1, l = -1, r = -1;
};
const int n = 140;
vector<string> v;
Token dep[140][140];
string s;
queue<pair<int, int>> q;
long long rez;
long long cost[256];
int endpoint[19600], sz[19600], tot;
bitset<140> joinedR[140], joinedD[140];
int cnt_unknown(Token elem) {
    return (elem.u == -1) + (elem.d == -1) + (elem.l == -1) + (elem.r == -1);
}
int cnt_vec(Token elem) {
    return (elem.u == 1) + (elem.d == 1) + (elem.l == 1) + (elem.r == 1);
}
char get_chr(Token elem) {
    if(elem.u == 1 && elem.r == 1)
        return 'L';
    if(elem.u == 1 && elem.d == 1)
        return '|';
    if(elem.u == 1 && elem.l == 1)
        return 'J';
    if(elem.r == 1 && elem.d == 1)
        return 'F';
    if(elem.r == 1 && elem.l == 1)
        return '-';
    if(elem.l == 1 && elem.d == 1)
        return '7';
    exit(1);
}
bool complete(Token& elem) {
    if(cnt_unknown(elem) == 0)
        return 1;
    if(cnt_unknown(elem) == 1 && cnt_vec(elem) == 2) {
        if(elem.u == -1)
            elem.u = 0;
        if(elem.d == -1)
            elem.d = 0;
        if(elem.l == -1)
            elem.l = 0;
        if(elem.r == -1)
            elem.r = 0;
        return 1;
    } else if(cnt_unknown(elem) == 1) {
        if(elem.u == -1)
            elem.u = 1;
        if(elem.d == -1)
            elem.d = 1;
        if(elem.l == -1)
            elem.l = 1;
        if(elem.r == -1)
            elem.r = 1;
        return 1;
    } else if(cnt_unknown(elem) == 2 && cnt_vec(elem) == 2) {
        if(elem.u == -1)
            elem.u = 0;
        if(elem.d == -1)
            elem.d = 0;
        if(elem.l == -1)
            elem.l = 0;
        if(elem.r == -1)
            elem.r = 0;
        return 1;
    } else if(cnt_unknown(elem) == 2 && cnt_vec(elem) == 0) {
        if(elem.u == -1)
            elem.u = 1;
        if(elem.d == -1)
            elem.d = 1;
        if(elem.l == -1)
            elem.l = 1;
        if(elem.r == -1)
            elem.r = 1;
        return 1;
    }
    return 0;
}
void complete_and_queue(int i, int j) {
    if(v[i][j] == '.' && complete(dep[i][j])) {
        v[i][j] = get_chr(dep[i][j]);
        q.push(make_pair(i, j));
    }
}
void join(int node1, int node2) {
    int end_node1 = endpoint[node1], end_node2 = endpoint[node2];
    int sum = sz[node1] + sz[node2];
    endpoint[end_node1] = end_node2;
    endpoint[end_node2] = end_node1;
    sz[end_node1] = sz[end_node2] = sum;
    if(sum == tot)
        return;
    int i1 = end_node1 / n, j1 = end_node1 % n, i2 = end_node2 / n, j2 = end_node2 % n;
    if(i1 == i2 && abs(j1 - j2) == 1) {
        if(j1 > j2)
            swap(j1, j2);
        if(dep[i1][j1].r == -1) {
            dep[i1][j1].r = dep[i2][j2].l = 0;
            complete_and_queue(i1, j1);
            complete_and_queue(i2, j2);
        }
    }
    if(j1 == j2 && abs(i1 - i2) == 1) {
        if(i1 > i2)
            swap(i1, i2);
        if(dep[i1][j1].d == -1) {
            dep[i1][j1].d = dep[i2][j2].u = 0;
            complete_and_queue(i1, j1);
            complete_and_queue(i2, j2);
        }
    }
}
void set_vec(int i, int j, int u, int d, int l, int r) {
    if(i - 1 >= 0)
        dep[i - 1][j].d = u;
    if(j - 1 >= 0)
        dep[i][j - 1].r = l;
    if(i + 1 < n)
        dep[i + 1][j].u = d;
    if(j + 1 < n)
        dep[i][j + 1].l = r;
    int poz = i * n + j;
    if(u && !joinedD[i - 1][j]) {
        joinedD[i - 1][j] = 1;
        join(poz, poz - n);
    }
    if(d && !joinedD[i][j]) {
        joinedD[i][j] = 1;
        join(poz, poz + n);
    }
    if(l && !joinedR[i][j - 1]) {
        joinedR[i][j - 1] = 1;
        join(poz, poz - 1);
    }
    if(r && !joinedR[i][j]) {
        joinedR[i][j] = 1;
        join(poz, poz + 1);
    }
}
int main() {
    while(in >> s)
        v.push_back(s);
    for(int i = 0; i < n * n; i++) {
        endpoint[i] = i;
        sz[i] = 1;
    }
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(v[i][j] == '#') {
                tot++;
                continue;
            }
            if(v[i][j] != '.') {
                if(v[i][j] == '-') {
                    dep[i][j].l = dep[i][j].r = 1;
                    dep[i][j].u = dep[i][j].d = 0;
                } else if(v[i][j] == '|') {
                    dep[i][j].u = dep[i][j].d = 1;
                    dep[i][j].l = dep[i][j].r = 0;
                } else if(v[i][j] == '7') {
                    dep[i][j].l = dep[i][j].d = 1;
                    dep[i][j].u = dep[i][j].r = 0;
                } else if(v[i][j] == 'J') {
                    dep[i][j].u = dep[i][j].l = 1;
                    dep[i][j].d = dep[i][j].r = 0;
                } else if(v[i][j] == 'F') {
                    dep[i][j].r = dep[i][j].d = 1;
                    dep[i][j].l = dep[i][j].u = 0;
                } else if(v[i][j] == 'L') {
                    dep[i][j].u = dep[i][j].r = 1;
                    dep[i][j].l = dep[i][j].d = 0;
                }
                q.push(make_pair(i, j));
                continue;
            }
            if(i - 1 < 0 || v[i - 1][j] == '#')
                dep[i][j].u = 0;
            if(j - 1 < 0 || v[i][j - 1] == '#')
                dep[i][j].l = 0;
            if(i + 1 >= n || v[i + 1][j] == '#')
                dep[i][j].d = 0;
            if(j + 1 >= n || v[i][j + 1] == '#')
                dep[i][j].r = 0;
            complete_and_queue(i, j);
        }
    }
    int i, j;
    while(!q.empty()) {
        i = q.front().first;
        j = q.front().second;
        q.pop();
        if(v[i][j] == '|')
            set_vec(i, j, 1, 1, 0, 0);
        else if(v[i][j] == '-')
            set_vec(i, j, 0, 0, 1, 1);
        else if(v[i][j] == 'L')
            set_vec(i, j, 1, 0, 0, 1);
        else if(v[i][j] == 'J')
            set_vec(i, j, 1, 0, 1, 0);
        else if(v[i][j] == 'F')
            set_vec(i, j, 0, 1, 0, 1);
        else if(v[i][j] == '7')
            set_vec(i, j, 0, 1, 1, 0);
        if(i - 1 >= 0)
            complete_and_queue(i - 1, j);
        if(j - 1 >= 0)
            complete_and_queue(i, j - 1);
        if(i + 1 < n)
            complete_and_queue(i + 1, j);
        if(j + 1 < n)
            complete_and_queue(i, j + 1);
    }
    cost['|'] = 2;
    cost['-'] = 3;
    cost['F'] = 5;
    cost['7'] = 7;
    cost['L'] = 11;
    cost['J'] = 13;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(v[i][j] == '#')
                continue;
            v[i][j] = get_chr(dep[i][j]);
            rez += cost[(int)v[i][j]] * (1 + i + j * 1000);
        }
    }
    cout << rez;
}
