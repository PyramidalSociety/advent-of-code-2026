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
void set_vec(int i, int j, int u, int d, int l, int r) {
    if(i - 1 >= 0)
        dep[i - 1][j].d = u;
    if(j - 1 >= 0)
        dep[i][j - 1].r = l;
    if(i + 1 < n)
        dep[i + 1][j].u = d;
    if(j + 1 < n)
        dep[i][j + 1].l = r;
}
int main() {
    while(in >> s)
        v.push_back(s);
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(v[i][j] == '#')
                continue;
            if(v[i][j] != '.') {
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
            if(complete(dep[i][j])) {
                v[i][j] = get_chr(dep[i][j]);
                q.push(make_pair(i, j));
            }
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
        if(i - 1 >= 0 && v[i - 1][j] == '.') {
            if(complete(dep[i - 1][j])) {
                v[i - 1][j] = get_chr(dep[i - 1][j]);
                q.push(make_pair(i - 1, j));
            }
        }
        if(j - 1 >= 0 && v[i][j - 1] == '.') {
            if(complete(dep[i][j - 1])) {
                v[i][j - 1] = get_chr(dep[i][j - 1]);
                q.push(make_pair(i, j - 1));
            }
        }
        if(i + 1 < n && v[i + 1][j] == '.') {
            if(complete(dep[i + 1][j])) {
                v[i + 1][j] = get_chr(dep[i + 1][j]);
                q.push(make_pair(i + 1, j));
            }
        }
        if(j + 1 < n && v[i][j + 1] == '.') {
            if(complete(dep[i][j + 1])) {
                v[i][j + 1] = get_chr(dep[i][j + 1]);
                q.push(make_pair(i, j + 1));
            }
        }
    }
    cost['|'] = 2;
    cost['-'] = 3;
    cost['F'] = 5;
    cost['7'] = 7;
    cost['L'] = 11;
    cost['J'] = 13;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(v[i][j] == '.' || v[i][j] == '#')
                continue;
            rez += cost[(int)v[i][j]] * (1 + i + j * 1000);
        }
    }
    cout << rez;
}
