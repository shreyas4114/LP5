#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

class Graph {
    int v;
    vector<vector<int>> adjMatrix;

public:
    Graph(int v) {
        this->v = v;
        adjMatrix.resize(v);
    }
    void addEdge(int u, int v) {
        adjMatrix[u].push_back(v);
        adjMatrix[v].push_back(u);
    }
    void dfs(int node) {
        vector<int> visited(v, 0);
        dfsUtil(node, visited);
    }
    void dfsParallel(int node) {
        vector<int> visited(v, 0);
        visited[node] = 1;
        #pragma omp parallel
        {
            #pragma omp single
            {
                #pragma omp task shared(visited)
                dfsParallelUtil(node, visited);
            }
        }
    }
    void bfs(int node){
        vector<int> visited(v,0);
        bfsUtil(node,visited);
    }
    void bfsParallel(int node){
        vector<int> visited(v,0);
        bfsParallelUtil(node,visited);
    }

private:
    void dfsUtil(int node, vector<int> &visited) {
        visited[node] = 1;
        for(auto nbr : adjMatrix[node]) {
            if(!visited[nbr]) {
                dfsUtil(nbr, visited);
            }
        }
    }

    void dfsParallelUtil(int node, vector<int> &visited) {
        for (int nbr : adjMatrix[node]) {
            bool doTask = false;

            #pragma omp critical
            {
                if (!visited[nbr]) {
                    visited[nbr] = 1;
                    doTask = true;
                }
            }

            if (doTask) {
                #pragma omp task shared(visited)
                dfsParallelUtil(nbr, visited);
            }
        }
        #pragma omp taskwait
    }

    void bfsUtil(int node, vector<int> &visited) {
        queue<int> q;
        q.push(node);
        visited[node] = 1;

        while(!q.empty()) {
            int curr = q.front();
            q.pop();

            for(auto nbr : adjMatrix[curr]) {
                if(!visited[nbr]) {
                    visited[nbr] = 1;
                    q.push(nbr);
                }
            }
        }
    } 

    void bfsParallelUtil(int node, vector<int> &visited) {
        vector<int> current;
        current.push_back(node);
        visited[node] = 1;

        while(!current.empty()) {
            vector<int> next;

            #pragma omp parallel for
            for(size_t i = 0; i < current.size(); ++i) {
                int curr = current[i];
                for(int nbr : adjMatrix[curr]) {
                    #pragma omp critical
                    {
                        if(!visited[nbr]) {
                            visited[nbr] = 1;
                            next.push_back(nbr);
                        }
                    }
                }
            }
            current = next;
        }
    }
};

int main() {
    const int n = 5000;
    const int m = 5000;
    Graph obj(n);

    // Build a simple connected graph with 5000 vertices and 5000 edges.
    // This creates a cycle of n nodes.
    for (int i = 0; i < n; ++i) {
        int u = i;
        int v = (i + 1) % n;
        obj.addEdge(u, v);
    }

    int start = 0;
    double t1, t2;

    t1 = omp_get_wtime();
    obj.bfsParallel(start);
    t2 = omp_get_wtime();
    cout << "Time required for parallel BFS : " << t2 - t1 << " seconds\n";

    t1 = omp_get_wtime();
    obj.dfsParallel(start);
    t2 = omp_get_wtime();
    cout << "Time required for parallel DFS : " << t2 - t1 << " seconds\n";

    t1 = omp_get_wtime();
    obj.bfs(start);
    t2 = omp_get_wtime();
    cout << "Time required for sequential BFS : " << t2 - t1 << " seconds\n";

    t1 = omp_get_wtime();
    obj.dfs(start);
    t2 = omp_get_wtime();
    cout << "Time required for sequential DFS : " << t2 - t1 << " seconds\n";

    return 0;
}