#include <bits/stdc++.h>
using namespace std;

class Manacher {
    vector<int> p;
    string t;

public:
    Manacher(const string& s) {
        // Transformar la cadena: "abc" -> "$#a#b#c#^"
        t = "$";
        for (char c : s) {
            t += '#'; t += c;
        }
        t += "#^";
        
        int n = t.size();
        p.assign(n, 0);
        int l = 1, r = 1;
        
        for (int i = 1; i < n - 1; i++) {
            p[i] = max(0, min(r - i, p[l + (r - i)])); // Espejo
            while (t[i - p[i]] == t[i + p[i]]) {
                p[i]++;
            }
            if (i + p[i] > r) {
                l = i - p[i];
                r = i + p[i];
            }
        }
    }

    // Retorna la longitud del palindromo mas largo
    int get_longest_palindrome() {
        int max_len = 0;
        for (int len : p) {
            max_len = max(max_len, len - 1);
        }
        return max_len;
    }

    // Verifica si la subcadena s[l..r] (0-indexada) es palindromo en O(1)
    bool is_palindrome(int l, int r) {
        int center = l + r + 2; 
        int len = r - l + 1;
        return (p[center] - 1) >= len;
    }
};