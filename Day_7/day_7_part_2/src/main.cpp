#include <bits/stdc++.h>
#include <Eigen/Sparse>
#include <Eigen/Dense>
using namespace std;
ifstream in("input.txt");
string s, curr;
int row;
vector<string> words;
map<string, int> idx;
vector<Eigen::Triplet<double>> mat;
vector<double> rhs1, rhs2;
vector<vector<string>> input;
map<string, vector<string>> g;
set<string> vstd;
pair<double, double> parse_coord(string c) {
    string a, b;
    for(auto elem : c) {
        if(elem == ',') {
            a = b;
            b.clear();
            continue;
        }
        b.push_back(elem);
    }
    return make_pair(stod(a), stod(b));
}
void add_to_idx(string aux) {
    if(!idx.count(aux)) {
        int sz = idx.size();
        idx[aux] = sz;
    }
}
void dfs(string node) {
    if(vstd.count(node))
        return;
    vstd.insert(node);
    for(auto nextNode : g[node])
        dfs(nextNode);
}
double solve(vector<double> rhs) {
    int m = idx.size();
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(row, m);
    for(auto& t : mat)
        A(t.row(), t.col()) += t.value();

    Eigen::VectorXd b = Eigen::Map<const Eigen::VectorXd>(rhs.data(), rhs.size());

    Eigen::VectorXd sol = A.completeOrthogonalDecomposition().solve(b);

    int i = idx["X"];
    Eigen::MatrixXd K = A.fullPivLu().kernel();
    if(K.row(i).cwiseAbs().maxCoeff() > 1e-9)
        exit(1);

    return sol(i);
}
int main() {
    while(getline(in, s)) {
        stringstream word(s);
        words.clear();
        while(word >> curr)
            words.push_back(curr);
        input.push_back(words);
        if(words[2] == "at")
            continue;
        else if(words[2] == "between") {
            g[words[0]].push_back(words[3]);
            g[words[0]].push_back(words[5]);
            g[words[3]].push_back(words[0]);
            g[words[3]].push_back(words[5]);
            g[words[5]].push_back(words[0]);
            g[words[5]].push_back(words[3]);
        } else {
            g[words[0]].push_back(words[4]);
            g[words[4]].push_back(words[0]);
        }
    }
    dfs("X");
    for(auto elem : input) {
        if(elem[2] == "at") {
            if(!vstd.count(elem[0]))
                continue;
            add_to_idx(elem[0]);
            double x = parse_coord(elem[3]).first, y = parse_coord(elem[3]).second;
            mat.emplace_back(row, idx[elem[0]], 1);
            rhs1.push_back(x);
            rhs2.push_back(y);
        } else if(elem[2] == "between") {
            if(!vstd.count(elem[0]) && !vstd.count(elem[3]) && !vstd.count(elem[5]))
                continue;
            add_to_idx(elem[0]);
            add_to_idx(elem[3]);
            add_to_idx(elem[5]);
            mat.emplace_back(row, idx[elem[0]], 2);
            mat.emplace_back(row, idx[elem[3]], -1);
            mat.emplace_back(row, idx[elem[5]], -1);
            rhs1.push_back(0);
            rhs2.push_back(0);
        } else {
            if(!vstd.count(elem[0]) && !vstd.count(elem[4]))
                continue;
            add_to_idx(elem[0]);
            add_to_idx(elem[4]);
            double x = parse_coord(elem[2]).first, y = parse_coord(elem[2]).second;
            mat.emplace_back(row, idx[elem[0]], 1);
            mat.emplace_back(row, idx[elem[4]], -1);
            rhs1.push_back(x);
            rhs2.push_back(y);
        }
        row++;
    }
    cout << solve(rhs1) << ',' << solve(rhs2);
}
