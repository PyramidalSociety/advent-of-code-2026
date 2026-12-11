#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
struct Token {
    char op1, op2;
    long long arg1, arg2;

    Token(char op1, long long arg1) : op1(op1), arg1(arg1) {
        op2 = arg2 = 0;
    }
    Token(char op1, long long arg1, char op2, long long arg2) : op1(op1), op2(op2), arg1(arg1), arg2(arg2) {}
};
struct Interval {
    long long st, dr, cost;

    Interval(long long st, long long dr, long long cost) : st(st), dr(dr), cost(cost) {}
};
vector<Token> tokens;
string s, word;
vector<string> words;
map<long long, long long> mars, next_mars;
vector<Interval> intrvls;
void add_next_mars(long long a, long long b, long long val) {
    if(a > b)
        return;
    next_mars[a] += val;
    next_mars[b + 1] -= val;
}
void transform_interval(long long a, long long b, long long val, Token& token) {
    if(a > b)
        return;

    if(token.op1 == '+')
        add_next_mars(a + token.arg1, b + token.arg1, val);
    else
        add_next_mars(token.arg1 - b, token.arg1 - a, val);
}
int main() {
    while(getline(in, s)) {
        stringstream get_word(s);
        words.clear();

        while(get_word >> word)
            words.push_back(word);

        if(words.size() == 9) {
            if(words[3][0] == '+')
                tokens.push_back(Token(words[3][0], stoll(words[4]), words[7][0], stoll(words[8])));
            else
                tokens.push_back(Token(words[3][0], stoll(words[2]), words[7][0], stoll(words[8])));
        } else {
            if(words[3][0] == '+')
                tokens.push_back(Token(words[3][0], stoll(words[4])));
            else
                tokens.push_back(Token(words[3][0], stoll(words[2])));
        }
    }
    mars[-1000000000000000000] = 1;
    mars[1000000000000000001] = -1;
    for(auto& token : tokens) {
        long long sum = 0;
        intrvls.clear();
        next_mars.clear();

        for(auto elem = mars.begin(); next(elem) != mars.end(); elem++) {
            sum += elem->second;
            if(sum)
                intrvls.push_back(Interval(elem->first, next(elem)->first - 1, sum));
        }

        for(auto& intrvl : intrvls) {
            if(!token.op2) {
                transform_interval(intrvl.st, intrvl.dr, intrvl.cost, token);
                continue;
            }
            if(token.op2 == '<') {
                transform_interval(intrvl.st, min(intrvl.dr, token.arg2 - 1), intrvl.cost, token);
                add_next_mars(max(intrvl.st, token.arg2), intrvl.dr, intrvl.cost);
            } else {
                add_next_mars(intrvl.st, min(intrvl.dr, token.arg2), intrvl.cost);
                transform_interval(max(intrvl.st, token.arg2 + 1), intrvl.dr, intrvl.cost, token);
            }
        }

        swap(mars, next_mars);
    }

    long long rez = 0;
    for(auto& elem : mars) {
        if(elem.first > 2026)
            break;
        rez += elem.second;
    }

    cout << rez;
}
