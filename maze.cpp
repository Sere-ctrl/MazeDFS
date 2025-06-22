#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
#include <unistd.h> // for usleep (animation)
#include <cstdlib>  // for system("clear")

using namespace std;

// Direction vectors: up, right, down, left
int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

const int MAX = 100;
char maze[MAX][MAX]; // Still used for input and display
int rows, cols;

// Represents a node in the graph
struct Node {
    int x, y;
    Node* parent; // To reconstruct the path
    vector<Node*> neighbors; // Adjacency list for the graph
    bool visited;

    Node(int _x, int _y, Node* _parent = nullptr) 
        : x(_x), y(_y), parent(_parent), visited(false) {}
};

void printMaze(Node* current = nullptr) {
    system("clear"); // use "cls" on Windows
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (current && i == current->x && j == current->y)
                cout << "@ "; // current position
            else
                cout << maze[i][j] << ' ';
        }
        cout << endl;
    }
    usleep(200000); // 200ms delay for animation
}

// DFS solver now operates on the graph (via the start node)
Node* dfsMazeSolver(Node* startNode) {
    stack<Node*> st;
    st.push(startNode);
    startNode->visited = true;

    while (!st.empty()) {
        Node* current = st.top();
        st.pop();

        printMaze(current); // animate current position

        if (maze[current->x][current->y] == 'E') {
            return current; // found the end
        }

        // Explore neighbors from the adjacency list
        for (Node* neighbor : current->neighbors) {
            if (!neighbor->visited) {
                neighbor->visited = true;
                neighbor->parent = current; // Set parent for path reconstruction
                st.push(neighbor);
            }
        }
    }

    return nullptr; // no path found
}

void markPathAndExport(Node* endNode, vector<pair<int, int>>& path) {
    Node* curr = endNode;
    while (curr) {
        if (maze[curr->x][curr->y] != 'S' && maze[curr->x][curr->y] != 'E')
            maze[curr->x][curr->y] = '*';

        path.push_back({curr->x, curr->y});
        curr = curr->parent;
    }
}

int main() {
    cout << "Enter number of rows and columns: ";
    cin >> rows >> cols;

    cout << "Enter maze (S=start, E=end, .=path, #=wall):\n";
    vector<vector<Node*>> graph(rows, vector<Node*>(cols));
    Node* startNode = nullptr;

    // First pass: create all nodes
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> maze[i][j];
            if (maze[i][j] != '#') {
                graph[i][j] = new Node(i, j);
                if (maze[i][j] == 'S') {
                    startNode = graph[i][j];
                }
            } else {
                graph[i][j] = nullptr;
            }
        }
    }

    if (!startNode) {
        cout << "Start point not found!" << endl;
        return 0;
    }
    
    // Second pass: build the graph by connecting neighbors
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (graph[i][j]) { // If it's not a wall
                for (int k = 0; k < 4; k++) {
                    int newX = i + dx[k];
                    int newY = j + dy[k];

                    // Check bounds and if neighbor is not a wall
                    if (newX >= 0 && newY >= 0 && newX < rows && newY < cols && graph[newX][newY]) {
                        graph[i][j]->neighbors.push_back(graph[newX][newY]);
                    }
                }
            }
        }
    }

    Node* endNode = dfsMazeSolver(startNode);

    if (endNode) {
        vector<pair<int, int>> path;
        markPathAndExport(endNode, path);

        // Reverse to get path from S to E
        reverse(path.begin(), path.end());

        cout << "\n✅ Path found! Path coordinates from S to E:\n";
        for (auto const& [x, y] : path) {
            cout << "(" << x << ", " << y << ") ";
        }
        cout << "\n\n📍 Maze with path marked:\n";
        printMaze();

    } else {
        cout << "❌ No path found from S to E." << endl;
    }

    // Memory cleanup
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            delete graph[i][j];
        }
    }

    return 0;
}
