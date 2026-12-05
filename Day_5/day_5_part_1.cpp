#include <bits/stdc++.h>
#include <string>
using namespace std;
ifstream in("input.txt");
string s;
vector<pair<string, int>> tokens;
set<int> st;
int rep(int nr, int arg) {
    int d1 = arg / 10 + '0';
    int d2 = arg % 10 + '0';
    string aux = to_string(nr);
    for(auto& elem : aux) {
        if(elem == d1)
            elem = d2;
    }
    return stoi(aux);
}
int oct(int nr) {
    if(nr == 0)
        return 0;
    string aux;
    while(nr) {
        aux.push_back(nr % 8 + '0');
        nr /= 8;
    }
    reverse(aux.begin(), aux.end());
    return stoi(aux);
}
int apply_token(int nr, pair<string, int> token) {
    if(token.first == "append")
        return nr * 10 + token.second;
    if(token.first == "mul")
        return nr * token.second;
    if(token.first == "div")
        return nr / token.second;
    if(token.first == "oct")
        return oct(nr);
    if(token.first == "div10")
        return nr / 10;
    return rep(nr, token.second);
}
int main() {
    string op;
    int arg;
    while(in >> s) {
        if(s.size() == 3) {
            op = "append";
            arg = s[1] - '0';
        } else if(s[1] == '*') {
            op = "mul";
            arg = s[2] - '0';
        } else if(s[1] == '/') {
            op = "div";
            arg = s[2] - '0';
        } else if(s[1] == 'o')
            op = "oct";
        else if(s[1] == 'b')
            op = "div10";
        else {
            op = "rep";
            arg = (s[1] - '0') * 10 + s[4] - '0';
        }
        tokens.push_back(make_pair(op, arg));
    }
    st.insert(0);
    for(int i = 0; i < tokens.size(); i++) {
        int nr1 = apply_token(0, tokens[i]);
        st.insert(nr1);
        for(int j = 0; j < tokens.size(); j++) {
            int nr2 = apply_token(nr1, tokens[j]);
            st.insert(nr2);
            for(int k = 0; k < tokens.size(); k++)
                st.insert(apply_token(nr2, tokens[k]));
        }
    }
    long long sum = 0;
    for(auto elem : st)
        sum += elem;
    cout << sum;
}
