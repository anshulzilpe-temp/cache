#include <iostream>
#include <string>
#include <vector>

using namespace std;

#define d 256
#define NO_OF_CHARS 256

// --- RABIN-KARP ---
void searchRabinKarp(string pat, string txt, int q) {
    int M = pat.length();
    int N = txt.length();
    int p = 0; // hash value for pattern
    int t = 0; // hash value for txt
    int h = 1;

    for (int i = 0; i < M - 1; i++)
        h = (h * d) % q;

    for (int i = 0; i < M; i++) {
        p = (d * p + pat[i]) % q;
        t = (d * t + txt[i]) % q;
    }

    for (int i = 0; i <= N - M; i++) {
        if (p == t) {
            bool match = true;
            for (int j = 0; j < M; j++) {
                if (txt[i + j] != pat[j]) {
                    match = false;
                    break;
                }
            }
            if (match) cout << "Rabin-Karp: Pattern found at index " << i << endl;
        }
        if (i < N - M) {
            t = (d * (t - txt[i] * h) + txt[i + M]) % q;
            if (t < 0) t = (t + q);
        }
    }
}

// --- FINITE AUTOMATA ---
int getNextState(string pat, int M, int state, int x) {
    if (state < M && x == pat[state]) return state + 1;
    for (int ns = state; ns > 0; ns--) {
        if (pat[ns - 1] == x) {
            bool isMatch = true;
            for (int i = 0; i < ns - 1; i++) {
                if (pat[i] != pat[state - ns + 1 + i]) {
                    isMatch = false;
                    break;
                }
            }
            if (isMatch) return ns;
        }
    }
    return 0;
}

void searchFiniteAutomata(string pat, string txt) {
    int M = pat.length();
    int N = txt.length();
    vector<vector<int>> TF(M + 1, vector<int>(NO_OF_CHARS));

    for (int state = 0; state <= M; ++state)
        for (int x = 0; x < NO_OF_CHARS; ++x)
            TF[state][x] = getNextState(pat, M, state, x);

    int state = 0;
    for (int i = 0; i < N; i++) {
        state = TF[state][txt[i]];
        if (state == M) cout << "Finite Automata: Pattern found at index " << i - M + 1 << endl;
    }
}

int main() {
    string txt, pat;
    cout << "Enter the text: ";
    getline(cin, txt);
    cout << "Enter the pattern: ";
    getline(cin, pat);
    
    cout << "\n--- Search Results ---\n";
    int q = 101; // Prime number for Rabin-Karp
    searchRabinKarp(pat, txt, q);
    searchFiniteAutomata(pat, txt);
    
    return 0;
}