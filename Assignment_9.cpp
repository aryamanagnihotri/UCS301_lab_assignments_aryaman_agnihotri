//Q1
void BFS(int start, int n) {
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    enqueue(start);
    visited[start] = 1;

    printf("BFS Traversal: ");

    while (front != -1 && front <= rear) {
        int node = dequeue();
        printf("%d ", node);

        for (int j = 0; j < n; j++) {
            if (adj[node][j] == 1 && visited[j] == 0) {
                enqueue(j);
                visited[j] = 1;
            }
        }
    }
}

//Q2
void DFS_Stack(int start, int n) {
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    push(start);

    printf("DFS Traversal: ");

    while (top != -1) {
        int node = pop();

        if (!visited[node]) {
            printf("%d ", node);
            visited[node] = 1;
        }
        for (int j = n - 1; j >= 0; j--) {
            if (adj[node][j] == 1 && visited[j] == 0) {
                push(j);
            }
        }
    }
}
//Q3
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for(int i = 0; i < n; i++) parent[i] = i;
    }

    int findParent(int x) {
        if(parent[x] == x) return x;
        return parent[x] = findParent(parent[x]); // Path compression
    }

    void unionSet(int a, int b) {
        a = findParent(a);
        b = findParent(b);

        if(rank[a] < rank[b]) parent[a] = b;
        else if(rank[a] > rank[b]) parent[b] = a;
        else {
            parent[b] = a;
            rank[a]++;
        }
    }
};

struct Edge {
    int u, v, w;
};

bool comp(Edge a, Edge b) {
    return a.w < b.w;
}

int main() {
    int n, e;
    cin >> n >> e;

    vector<Edge> edges(e);

    for(int i = 0; i < e; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end(), comp);

    DSU dsu(n);

    int mstWeight = 0;
    vector<Edge> result;

    for(auto &it : edges) {
        if(dsu.findParent(it.u) != dsu.findParent(it.v)) {
            dsu.unionSet(it.u, it.v);
            mstWeight += it.w;
            result.push_back(it);
        }
    }

    cout << "Edges in MST (Kruskal):\n";
    for(auto &e : result) {
        cout << e.u << " -- " << e.v << " == " << e.w << "\n";
    }

    cout << "Total MST Weight = " << mstWeight << endl;

    return 0;
}
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> pii; // (weight, node)

int main() {
    int n, e;
    cin >> n >> e;

    vector<vector<pii>> adj(n);

    for(int i = 0; i < e; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    vector<bool> inMST(n, false);
    priority_queue<pii, vector<pii>, greater<pii>> pq;

    pq.push({0, 0}); // start from node 0
    int totalWeight = 0;

    cout << "Edges in MST (Prim):\n";

    while(!pq.empty()) {
        auto [weight, node] = pq.top();
        pq.pop();

        if(inMST[node]) continue;

        inMST[node] = true;
        totalWeight += weight;

        for(auto &edge : adj[node]) {
            int wt = edge.first;
            int next = edge.second;

            if(!inMST[next]) {
                pq.push({wt, next});
            }
        }
    }

    cout << "Total MST Weight = " << totalWeight << endl;

    return 0;
}
//Q4
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> pii; 
// first = distance, second = node

int main() {
    int n, e;
    cin >> n >> e;

    vector<vector<pii>> adj(n);

    // Input edges (u v w)
    for(int i = 0; i < e; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // remove this if graph is directed
    }

    int src;
    cin >> src;

    // Distance array
    vector<int> dist(n, 1e9);
    dist[src] = 0;

    // Min-heap: (distance, node)
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, src});

    while(!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        // Ignore if we already found a better path
        if(d > dist[node]) continue;

        for(auto &edge : adj[node]) {
            int next = edge.first;
            int weight = edge.second;

            if(dist[node] + weight < dist[next]) {
                dist[next] = dist[node] + weight;
                pq.push({dist[next], next});
            }
        }
    }

    cout << "Shortest distances from source " << src << ":\n";
    for(int i = 0; i < n; i++) {
        cout << "Node " << i << " : " << dist[i] << "\n";
    }

    return 0;
}
