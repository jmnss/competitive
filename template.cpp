#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// =========================
//  Utilidades string
// =========================

static inline string trim(const string& s) {
    int i = 0, j = (int)s.size() - 1;
    while (i <= j && isspace((unsigned char)s[i])) i++;
    while (j >= i && isspace((unsigned char)s[j])) j--;
    return (i > j) ? "" : s.substr(i, j - i + 1);
}

static inline vector<string> split_csv(const string& s) {
    vector<string> out;
    string cur;
    for (char c : s) {
        if (c == ',') {
            out.push_back(cur);
            cur.clear();
        } else cur.push_back(c);
    }
    out.push_back(cur);
    return out;
}

static inline vector<string> split_by_delims(const string& s, const string& delims = " \t,;|:") {
    // Split por cualquiera de los delimitadores
    vector<string> out;
    string cur;
    for (char c : s) {
        if (delims.find(c) != string::npos) {
            if (!cur.empty()) out.push_back(cur);
            cur.clear();
        } else cur.push_back(c);
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}

static inline vector<long long> ints_from_line(const string& s) {
    // Extrae enteros (incluye negativos) desde una línea
    vector<long long> out;
    long long sign = 1, val = 0;
    bool in = false, neg = false;

    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (c == '-' && (i + 1 < (int)s.size()) && isdigit((unsigned char)s[i + 1])) {
            neg = true; sign = -1; val = 0; in = true;
            i++; // avanzar al primer dígito
            val = s[i] - '0';
        } else if (isdigit((unsigned char)c)) {
            if (!in) { in = true; neg = false; sign = 1; val = 0; }
            val = val * 10 + (c - '0');
        } else {
            if (in) {
                out.push_back(sign * val);
                in = false;
            }
        }
    }
    if (in) out.push_back(sign * val);
    return out;
}

// =========================
//  Utilidades matemáticas
// =========================
static inline ll gcdll(ll a, ll b) { return std::gcd(a, b); }
static inline ll lcmll(ll a, ll b) { return a / gcdll(a, b) * b; }

static inline ll powmod(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = (ll)((__int128)r * a % mod);
        a = (ll)((__int128)a * a % mod);
        e >>= 1;
    }
    return r;
}

// =========================
//  Lectura hasta EOF por líneas
// =========================
vector<string> read_all_lines() {
    vector<string> lines;
    string line;
    while (getline(cin, line)) lines.push_back(line);
    return lines;
}

// =========================
//  Solve
// =========================
void solve() {
    /*
      Estrategia:
      - Si todo es numérico y grande: cin >> x (con fast io) suele bastar.
      - Si hay líneas mezcladas/raras: getline + parsing (split / ints_from_line).
      - CSV: split_csv(line).
      - Separadores mixtos: split_by_delims(line).
    */

    // --- EJEMPLO 1: tokens rápidos ---
    // int n; cin >> n;
    // vector<ll> a(n);
    // for (int i = 0; i < n; i++) cin >> a[i];
    // ll sum = 0; for (ll x : a) sum += x;
    // cout << sum << "\n";
    // return;

    // --- EJEMPLO 2: lectura por líneas hasta EOF ---
    // auto lines = read_all_lines();
    // for (auto &ln : lines) {
    //     auto nums = ints_from_line(ln);
    //     ...
    // }

    // --- EJEMPLO 3: CSV ---
    // string line; getline(cin, line);
    // auto parts = split_csv(line);
    // ...

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
