#include<iostream>
using namespace std;

const int MAXSIZE = 10;

class Node {
public:
    int vertex;
    int weight;
    Node* next;

    Node(int v, int w) {
        vertex = v;
        weight = w;
        next = NULL;
    }
};

class Graph {
private:
    int adjmat[MAXSIZE][MAXSIZE];
    Node* adjlist[MAXSIZE];
    bool visited[MAXSIZE];
    int vertices;

public:

    Graph(int n) {
        vertices = n;

        for (int i = 0; i < vertices; i++) {
            adjlist[i] = NULL;
            visited[i] = false;

            for (int j = 0; j < vertices; j++) {
                adjmat[i][j] = 0;
            }
        }
    }

    void insert(Node*& head, int v, int w) {
        Node* newnode = new Node(v, w);

        if (head == NULL) {
            head = newnode;
            return;
        }

        Node* temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newnode;
    }

    void addEdge(int u, int v, int w) {
        adjmat[u][v] = w;
        adjmat[v][u] = w;

        insert(adjlist[u], v, w);
        insert(adjlist[v], u, w);
    }

    void displayAdjMatrix() {
        cout << "\nAdjacency Matrix:\n";

        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                cout << adjmat[i][j] << " ";
            }

            cout << endl;
        }
    }

    void displayAdjList() {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < vertices; i++) {
            cout << i << " -> ";

            Node* temp = adjlist[i];

            while (temp != NULL) {
                cout << "(" << temp->vertex << ", " << temp->weight << ") ";

                temp = temp->next;
            }

            cout << endl;
        }
    }

    void BFS(int start) {
        for (int i = 0; i < vertices; i++) {
            visited[i] = false;
        }

        int queue[MAXSIZE];
        int front = 0;
        int rear = 0;

        visited[start] = true;
        queue[rear] = start;
        rear++;

        cout << "\nBFS Traversal: ";

        while (front < rear) {
            int current = queue[front];
            front++;

            cout << current << " ";

            for (int i = 0; i < vertices; i++) {
                if (adjmat[current][i] != 0 && visited[i] == false) {
                    visited[i] = true;
                    queue[rear] = i;
                    rear++;
                }
            }
        }
    }

    void DFSRecursive(int current) {
        visited[current] = true;

        cout << current << " ";

        for (int i = 0; i < vertices; i++) {
            if (adjmat[current][i] != 0 && visited[i] == false) {
                DFSRecursive(i);
            }
        }
    }

    void DFS(int start) {
        for (int i = 0; i < vertices; i++) {
            visited[i] = false;
        }

        cout << "\nDFS Traversal: ";

        DFSRecursive(start);
    }
    bool hascyle(int u,int parent){
    	visited[u]=true;
    	for(int v=0;v<MAXSIZE;v++){
    		if(adjmat[u][v]==1){
    			if(visited[v]!=true){
    				if(hascycle(v,u)){
    					return true;
					}
				}
				else if(v!=parent){
					return true;
				}
			}
		}
		return false;
	}

    ~Graph() {
        for (int i = 0; i < vertices; i++) {
            Node* temp = adjlist[i];

            while (temp != NULL) {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
};

int main() {

    int n, m;

    cout << "Enter number of vertices: ";
    cin >> n;

    if (n <= 0 || n > MAXSIZE) {
        cout << "Invalid number of vertices";
        return 0;
    }

    cout << "Enter number of edges: ";
    cin >> m;

    int maxEdges = (n * (n - 1)) / 2;

    if (m < 0 || m > maxEdges) {
        cout << "Invalid number of edges";
        return 0;
    }

    Graph g(n);

    for (int i = 0; i < m; i++) {
        int u, v, w;

        cout << "Enter source, destination and weight: ";
        cin >> u >> v >> w;

        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            cout << "Invalid vertices. Try again.\n";
            i--;
            continue;
        }

        g.addEdge(u, v, w);
    }

    g.displayAdjMatrix();
    g.displayAdjList();

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= n) {
        cout << "Invalid starting vertex";
        return 0;
    }

    g.BFS(start);
    g.DFS(start);

    return 0;
}

