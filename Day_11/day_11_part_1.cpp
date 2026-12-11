#include <bits/stdc++.h>
using namespace std;
ifstream in("input.txt");
long long acc = 2026;
string s, word;
vector<string> words;
int main() {
    while(getline(in, s)) {
        stringstream get_word(s);
        words.clear();
        while(get_word >> word)
            words.push_back(word);
        if(words.size() == 9 && ((words[7] == "<" && acc >= stoll(words[8])) || (words[7] == ">" && acc <= stoll(words[8]))))
            continue;
        if(words[3] == "+")
            acc += stoll(words[4]);
        else
            acc = stoll(words[2]) - acc;
    }
    cout << acc;
}
