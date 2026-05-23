#include <iostream>
#include <list>
using namespace std;

class Graph {
    int V;
    list<int> *adj;
    void DFSUtil(int v, bool visited[]);
public:
    Graph(int V);
    ~Graph();
    void addEdge(int v, int w);
    bool DFS(int s, int t);
};

Graph::Graph(int V) {
    this->V = V;
    adj = new list<int>[V];

}

Graph::~Graph() {
    delete[] adj;
}

void Graph::addEdge(int v, int w) {
    adj[v].push_back(w);
}

void Graph::DFSUtil(int v, bool visited[]) {
    visited[v] = true;
    list<int>::iterator i;
    for (i = adj[v].begin(); i != adj[v].end(); i++) {
        if (!visited[*i]) {
            DFSUtil(*i, visited);
        }
    }   

}

bool Graph::DFS(int s, int t) {
    bool *visited = new bool[V];
    for (int i = 0; i < V; i++) {
        visited[i] = false;
    }

    DFSUtil(s, visited);

    bool reached = visited[t];
    delete[] visited;
    return reached;

}


int main () {
    int N, K;
    cin >> N >> K;

    Graph g(N);

    for (int i = 0; i < K; i++) {
        int A, B;
        cin >> A >> B;
        g.addEdge(A, B);
    }

    int S, T;
    cin >> S >> T;

    if (g.DFS(S, T)){
    cout << "T" << endl;
    } else {
    cout << "F" << endl;
    }
     
    return 0;
}