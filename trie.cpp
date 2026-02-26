#include <bits/stdc++.h>
using namespace std;

// Trie para Maximo XOR (Cambiar a MAX_BIT = 26 y la logica para strings normales)
class BitTrie {
private:
    struct Node {
        int child[2];
        int count;
        Node() { child[0] = child[1] = -1; count = 0; }
    };
    vector<Node> trie;
    const int MAX_BIT = 30; // Para numeros hasta 10^9

public:
    BitTrie() {
        trie.emplace_back(); // Nodo raiz
    }

    void insert(int num) {
        int node = 0;
        trie[node].count++;
        for (int i = MAX_BIT; i >= 0; i--) {
            int bit = (num >> i) & 1;
            if (trie[node].child[bit] == -1) {
                trie[node].child[bit] = trie.size();
                trie.emplace_back();
            }
            node = trie[node].child[bit];
            trie[node].count++;
        }
    }

    void remove(int num) {
        int node = 0;
        trie[node].count--;
        for (int i = MAX_BIT; i >= 0; i--) {
            int bit = (num >> i) & 1;
            node = trie[node].child[bit];
            trie[node].count--;
        }
    }

    int get_max_xor(int num) {
        int node = 0, ans = 0;
        for (int i = MAX_BIT; i >= 0; i--) {
            int bit = (num >> i) & 1;
            int opposite_bit = bit ^ 1;
            
            if (trie[node].child[opposite_bit] != -1 && trie[trie[node].child[opposite_bit]].count > 0) {
                ans |= (1 << i);
                node = trie[node].child[opposite_bit];
            } else if (trie[node].child[bit] != -1 && trie[trie[node].child[bit]].count > 0) {
                node = trie[node].child[bit];
            } else {
                break; // El Trie esta vacio
            }
        }
        return ans;
    }
};