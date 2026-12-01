#include <iostream>
#include <vector>
#include <queue>

using namespace std;
class Graph
{
    int vertices;
    vector<vector<int>> adj;
public:

    Graph(int n)
    {
        vertices = n;
        adj.resize(n);
    }
    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    void display()
    {
        cout << "\nAdjacency List:\n";

        for(int i = 0; i < vertices; i++)
        {
            cout << i << " : ";

            for(int j = 0; j < adj[i].size(); j++)
                cout << adj[i][j] << " ";

            cout << endl;
        }
    }
    void BFS(int start)
    {
        vector<bool> visited(vertices, false);
        queue<int> q;

        cout << "\nBFS Traversal: ";

        visited[start] = true;
        q.push(start);

        while(!q.empty())
        {
            int current = q.front();
            q.pop();

            cout << current << " ";

            for(int i = 0; i < adj[current].size(); i++)
            {
                int next = adj[current][i];

                if(!visited[next])
                {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
        cout << endl;
    }
    void DFSHelper(int node, vector<bool> &visited)
    {
        visited[node] = true;

        cout << node << " ";

        for(int i = 0; i < adj[node].size(); i++)
        {
            int next = adj[node][i];

            if(!visited[next])
                DFSHelper(next, visited);
        }
    }
    void DFS(int start)
    {
        vector<bool> visited(vertices, false);

        cout << "\nDFS Traversal: ";

        DFSHelper(start, visited);

        cout << endl;
    }
    bool cycleHelper(int node, vector<bool> &visited, int parent)
    {
        visited[node] = true;

        for(int i = 0; i < adj[node].size(); i++)
        {
            int next = adj[node][i];

            if(!visited[next])
            {
                if(cycleHelper(next, visited, node))
                    return true;
            }

            else if(next != parent)
                return true;
        }
        return false;
    }
    bool hasCycle()
    {
        vector<bool> visited(vertices, false);

        for(int i = 0; i < vertices; i++)
        {
            if(!visited[i] && cycleHelper(i, visited, -1))
                return true;
        }
        return false;
    }
};
int main()
{
    int n, e;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    Graph graph(n);

    cout << "Enter edges:\n";
    for(int i = 0; i < e; i++)
    {
        int u, v;
        cin >> u >> v;

        graph.addEdge(u, v);
    }
    graph.display();
    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;
    graph.BFS(start);
    graph.DFS(start);

    if(graph.hasCycle())
        cout << "\nCycle Detected in Graph\n";
    else
        cout << "\nNo Cycle Found in Graph\n";
    return 0;
}