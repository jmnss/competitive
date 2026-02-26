#include <bits/stdc++.h>
using namespace std;

class TwoSAT {
    int n;
    vector<vector<int>> adj;
    vector<int> dfn, low, scc, comp;
    vector<bool> in_stack;
    stack<int> st;
    int timer, scc_cnt;

    void dfs(int u) {
        dfn[u] = low[u] = ++timer;
        st.push(u);
        in_stack[u] = true;

        for (int v : adj[u]) {
            if (!dfn[v]) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (in_stack[v]) {
                low[u] = min(low[u], dfn[v]);
            }
        }

        if (low[u] == dfn[u]) {
            scc_cnt++;
            while (true) {
                int v = st.top(); st.pop();
                in_stack[v] = false;
                comp[v] = scc_cnt;
                if (u == v) break;
            }
        }
    }

public:
    // n es el numero de variables booleanas
    TwoSAT(int n) : n(n), adj(2 * n), dfn(2 * n, 0), low(2 * n, 0), comp(2 * n, 0), in_stack(2 * n, false), timer(0), scc_cnt(0) {}

    // Retorna el nodo que representa la variable x (true) o !x (false)
    int node(int x, bool val) {
        return x + (val ? 0 : n);
    }

    // Agrega clausula: (x OR y). valX y valY indican si la variable esta negada.
    void add_clause_or(int x, bool valX, int y, bool valY) {
        adj[node(x, !valX)].push_back(node(y, valY));
        adj[node(y, !valY)].push_back(node(x, valX));
    }

    // Agrega condicion: si x es valX ENTONCES y es valY
    void add_implication(int x, bool valX, int y, bool valY) {
        add_clause_or(x, !valX, y, valY);
    }

    bool solve(vector<bool>& assignment) {
        for (int i = 0; i < 2 * n; i++) {
            if (!dfn[i]) dfs(i);
        }
        assignment.assign(n, false);
        for (int i = 0; i < n; i++) {
            if (comp[i] == comp[i + n]) return false; // x y !x en el mismo SCC
            // En Tarjan, los componentes se descubren en orden topologico inverso
            assignment[i] = comp[i] < comp[i + n];
        }
        return true;
    }
};