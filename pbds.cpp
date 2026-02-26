#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

// Cambiar 'int' por 'long long' o 'pair<int, int>' si necesitas multiset
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;

/*
 Uso de ordered_set:
 ordered_set st;
 st.insert(5); st.insert(2); st.insert(8);
 
 1. find_by_order(k): Retorna un iterador al k-esimo elemento (0-indexado).
    cout << *st.find_by_order(1) << endl; // Imprime 5
 
 2. order_of_key(k): Retorna el numero de elementos ESTRICTAMENTE menores que k.
    cout << st.order_of_key(6) << endl; // Imprime 2 (los elementos son 2 y 5)
*/