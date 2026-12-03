#include <iostream>
using namespace std;

const int V = 6;

int adj[V][V];
int indegree[V];

void addEdge(int u, int v)
{
    adj[u][v] = 1;
}

void topologicalSort()
{
    for (int u = 0; u < V; u++)
    {
        for (int v = 0; v < V; v++)
        {
            if (adj[u][v] == 1)
            {
                indegree[v]++;
            }
        }
    }

    int q[V];
    int front = 0;
    int rear = 0;

    for (int u = 0; u < V; u++)
    {
        if (indegree[u] == 0)
        {
            q[rear++] = u;
        }
    }

    int count = 0;

    while (front < rear)
    {
        int u = q[front++];

        cout << u << " ";
        count++;

        for (int v = 0; v < V; v++)
        {
            if (adj[u][v] == 1)
            {
                indegree[v]--;

                if (indegree[v] == 0)
                {
                    q[rear++] = v;
                }
            }
        }
    }

    cout << endl;

    if (count != V)
    {
        cout << "Graph has a cycle, no topological order!" << endl;
    }
}

int main()
{
    addEdge(5, 2);
    addEdge(5, 0);
    addEdge(4, 0);
    addEdge(4, 1);
    addEdge(2, 3);
    addEdge(3, 1);

    cout << "Topological Order: ";

    topologicalSort();

    return 0;
}
