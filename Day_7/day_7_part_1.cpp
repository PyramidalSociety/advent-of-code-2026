#include <bits/stdc++.h>
#include <utility>
using namespace std;
ifstream in("input.txt");
string s, curr;
vector<string> words;
map<string, pair<float, float>> coord;
map<string, int> frecv, dep;
map<string, vector<string>> g;
queue<string> q;
pair<float, float> parse_coord(string c) {
    string a, b;
    for(auto elem : c) {
        if(elem == ',') {
            a = b;
            b.clear();
            continue;
        }
        b.push_back(elem);
    }
    return make_pair(stof(a), stof(b));
}
int main() {
    while(getline(in, s)) {
        stringstream word(s);
        words.clear();
        while(word >> curr)
            words.push_back(curr);
        if(words[2] == "at") {
            frecv[words[0]] = 0;
            dep[words[0]] = 1;
            coord[words[0]] = parse_coord(words[3]);
            q.push(words[0]);
        } else if(words[2] == "between") {
            frecv[words[0]] = dep[words[0]] = 2;
            coord[words[0]] = make_pair(0, 0);
            g[words[3]].push_back(words[0]);
            g[words[5]].push_back(words[0]);
        } else {
            frecv[words[0]] = dep[words[0]] = 1;
            coord[words[0]] = parse_coord(words[2]);
            g[words[4]].push_back(words[0]);
        }
    }
    while(!q.empty()) {
        string node = q.front();
        q.pop();
        coord[node].first /= (float)dep[node];
        coord[node].second /= (float)dep[node];
        for(auto nextNode : g[node]) {
            coord[nextNode].first += coord[node].first;
            coord[nextNode].second += coord[node].second;
            frecv[nextNode]--;
            if(!frecv[nextNode])
                q.push(nextNode);
        }
    }
    cout << coord["SHOVEL"].first << ',' << coord["SHOVEL"].second;
}
