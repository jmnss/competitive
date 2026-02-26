#include <bits/stdc++.h>
using namespace std;

const int BLOCK_SIZE = 316; // Aprox sqrt(N)

struct Query {
    int l, r, id;
    bool operator<(const Query& other) const {
        if (l / BLOCK_SIZE != other.l / BLOCK_SIZE)
            return l < other.l;
        // Optimizacion: ordenamiento en zigzag para que el puntero derecho se mueva menos
        return ((l / BLOCK_SIZE) & 1) ? (r < other.r) : (r > other.r);
    }
};

class MosAlgorithm {
private:
    vector<int> current_ans;
    int current_result = 0;
    // Aqui pones las estructuras necesarias para mantener el estado (ej. un arreglo de frecuencias)
    vector<int> freq;

    void add(int idx, const vector<int>& arr) {
        // Logica para agregar el elemento arr[idx]
        if (freq[arr[idx]] == 0) current_result++;
        freq[arr[idx]]++;
    }

    void remove(int idx, const vector<int>& arr) {
        // Logica para remover el elemento arr[idx]
        freq[arr[idx]]--;
        if (freq[arr[idx]] == 0) current_result--;
    }

public:
    MosAlgorithm(int max_val) {
        freq.assign(max_val + 1, 0);
    }

    vector<int> process(const vector<int>& arr, vector<Query>& queries) {
        int q = queries.size();
        vector<int> answers(q);
        sort(queries.begin(), queries.end());

        int cur_l = 0, cur_r = -1;

        for (const auto& q : queries) {
            while (cur_l > q.l) { cur_l--; add(cur_l, arr); }
            while (cur_r < q.r) { cur_r++; add(cur_r, arr); }
            while (cur_l < q.l) { remove(cur_l, arr); cur_l++; }
            while (cur_r > q.r) { remove(cur_r, arr); cur_r--; }
            answers[q.id] = current_result;
        }
        return answers;
    }
};