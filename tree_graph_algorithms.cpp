// Trees and Graphs: DFS, BFS, tree traversals, search and Kruskal's MST
// Compile: g++ -std=c++11 tree_graph_algorithms.cpp -o algo
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
#include <cmath>
using namespace std;

const int MAX = 20;      // maximum number of vertices
bool stepMode = true;    // wait for Enter between steps

// Reads a whole number between low and high
int readInt(string message, int low, int high) {
    int value;
    while (true) {
        cout << message;
        bool ok = (cin >> value) && value >= low && value <= high;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');          // clear the rest of the line
        if (ok) return value;
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}

void pauseStep() {
    if (!stepMode) return;
    cout << "(press Enter for the next step)";
    string line;
    getline(cin, line);
}

// ====================== DRAWING CANVAS ======================
typedef vector<string> Canvas;

void writeText(Canvas &c, int row, int col, const string &text) {
    for (size_t i = 0; i < text.size(); i++) {
        int x = col + (int)i;
        if (row >= 0 && row < (int)c.size() && x >= 0 && x < (int)c[row].size())
            c[row][x] = text[i];
    }
}

void printCanvas(const Canvas &c) {
    cout << "\n";
    for (size_t i = 0; i < c.size(); i++) {
        size_t end = c[i].find_last_not_of(' ');
        if (end != string::npos) cout << "  " << c[i].substr(0, end + 1) << "\n";
        else cout << "\n";
    }
}

// [x] = current, *x* = visited, (x) = not visited yet
string nodeLabel(int value, bool current, bool visited) {
    string v = to_string(value);
    if (current) return "[" + v + "]";
    if (visited) return "*" + v + "*";
    return "(" + v + ")";
}

void printLegend() {
    cout << "[x] current   *x* visited   (x) not visited\n";
}

void printList(string label, const vector<int> &items) {
    cout << label << "[ ";
    for (size_t i = 0; i < items.size(); i++) cout << items[i] << " ";
    cout << "]";
}

// ====================== TREE (Binary Search Tree) ======================
struct Node {
    int data;
    Node *left;
    Node *right;
};

// Smaller values go left, larger values go right
Node *insertNode(Node *root, int value) {
    if (root == nullptr) return new Node{value, nullptr, nullptr};
    if (value < root->data) root->left = insertNode(root->left, value);
    else if (value > root->data) root->right = insertNode(root->right, value);
    else cout << value << " is already in the tree, skipped.\n";
    return root;
}

// ---------- Tree picture (root on top) ----------
const int GAP = 6;      // horizontal space for each node

// The inorder position of a node decides its column
void paintNode(Canvas &c, Node *node, int depth, int &index,
               const vector<int> &visited, int current, int &myColumn) {
    int leftColumn = -1, rightColumn = -1;
    if (node->left)
        paintNode(c, node->left, depth + 1, index, visited, current, leftColumn);
    myColumn = index++ * GAP + GAP / 2;
    if (node->right)
        paintNode(c, node->right, depth + 1, index, visited, current, rightColumn);

    int row = depth * 3;
    bool seen = find(visited.begin(), visited.end(), node->data) != visited.end();
    string label = nodeLabel(node->data, node->data == current, seen);
    writeText(c, row, myColumn - (int)label.size() / 2, label);

    if (leftColumn >= 0 || rightColumn >= 0) {      // draw the branches
        int from = leftColumn >= 0 ? leftColumn : myColumn;
        int to = rightColumn >= 0 ? rightColumn : myColumn;
        for (int x = from; x <= to; x++) writeText(c, row + 1, x, "-");
        writeText(c, row + 1, myColumn, "+");
        if (leftColumn >= 0) {
            writeText(c, row + 1, leftColumn, "+");
            writeText(c, row + 2, leftColumn, "|");
        }
        if (rightColumn >= 0) {
            writeText(c, row + 1, rightColumn, "+");
            writeText(c, row + 2, rightColumn, "|");
        }
    }
}

int height(Node *root) {
    if (root == nullptr) return 0;
    return 1 + max(height(root->left), height(root->right));
}

int countNodes(Node *root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

const int NONE = 100000;      // means "no current node"

void drawTree(Node *root, const vector<int> &visited = vector<int>(), int current = NONE) {
    if (root == nullptr) return;
    Canvas c(height(root) * 3 - 2, string(countNodes(root) * GAP + GAP, ' '));
    int index = 0, column = 0;
    paintNode(c, root, 0, index, visited, current, column);
    printCanvas(c);
}

// DFS on a tree: Root, Left, Right
void preorder(Node *root, vector<int> &order) {
    if (root == nullptr) return;
    order.push_back(root->data);
    preorder(root->left, order);
    preorder(root->right, order);
}

// DFS on a tree: Left, Root, Right (gives sorted order in a BST)
void inorder(Node *root, vector<int> &order) {
    if (root == nullptr) return;
    inorder(root->left, order);
    order.push_back(root->data);
    inorder(root->right, order);
}

// DFS on a tree: Left, Right, Root
void postorder(Node *root, vector<int> &order) {
    if (root == nullptr) return;
    postorder(root->left, order);
    postorder(root->right, order);
    order.push_back(root->data);
}

// BFS on a tree: visit level by level using a queue
void levelOrder(Node *root, vector<int> &order) {
    if (root == nullptr) return;
    queue<Node *> q;
    q.push(root);
    while (!q.empty()) {
        Node *current = q.front();
        q.pop();
        order.push_back(current->data);
        if (current->left) q.push(current->left);
        if (current->right) q.push(current->right);
    }
}

// Shows a traversal one node at a time
void animateTree(Node *root, const string &name, const vector<int> &order) {
    vector<int> visited;
    for (size_t i = 0; i < order.size(); i++) {
        cout << "\n--- " << name << ", step " << i + 1 << ": visit " << order[i] << " ---";
        drawTree(root, visited, order[i]);
        visited.push_back(order[i]);
        printList("Visited so far: ", visited);
        cout << "\n";
        printLegend();
        pauseStep();
    }
    printList(name + " order: ", order);
    cout << "\n";
}

void searchTree(Node *root, int key) {
    Node *node = root;
    vector<int> path;
    int step = 1;
    while (node != nullptr) {
        cout << "\nStep " << step++ << ": compare " << key << " with " << node->data;
        drawTree(root, path, node->data);
        path.push_back(node->data);
        if (key == node->data) { cout << "Found " << key << "!\n"; return; }
        if (key < node->data) { cout << key << " is smaller -> go left\n"; node = node->left; }
        else { cout << key << " is larger -> go right\n"; node = node->right; }
        pauseStep();
    }
    cout << key << " is not in the tree.\n";
}

void deleteTree(Node *root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// ====================== GRAPH (Adjacency Matrix) ======================
// graph[u][v] = 0 means no edge, otherwise it stores the weight
int graph[MAX + 1][MAX + 1];
int vertices = 0;
bool sampleLayout = false;

// Screen position of a vertex
void position(int v, int &row, int &col) {
    if (sampleLayout) {                       // neat layout for the sample graph
        int r[] = {0, 7, 1, 13, 1, 13, 7};
        int c[] = {0, 4, 22, 22, 46, 46, 64};
        row = r[v];
        col = c[v];
    } else {                                  // own graph: place on an oval
        double angle = 3.14159265 + 2 * 3.14159265 * (v - 1) / vertices;
        row = (int)round(12 + 11 * sin(angle));
        col = (int)round(36 + 31 * cos(angle));
    }
}

// mark[u][v]: 0 = normal edge, 1 = chosen edge, 2 = edge being checked
void drawGraph(const bool visited[], int current, const int mark[MAX + 1][MAX + 1]) {
    Canvas c(sampleLayout ? 15 : 25, string(76, ' '));
    // 1) edges (normal ones first, so chosen edges stay on top)
    for (int pass = 0; pass <= 2; pass++)
        for (int u = 1; u <= vertices; u++)
            for (int v = u + 1; v <= vertices; v++) {
                if (!graph[u][v] || mark[u][v] != pass) continue;
                int r1, c1, r2, c2;
                position(u, r1, c1);
                position(v, r2, c2);
                int dr = r2 - r1, dc = c2 - c1;
                int steps = max(abs(dr), abs(dc));
                string pen;
                if (pass == 1) pen = "#";
                else if (pass == 2) pen = "?";
                else if (abs(dr) * 6 < abs(dc)) pen = "-";
                else if (abs(dc) * 3 < abs(dr)) pen = "|";
                else pen = (dr * dc > 0) ? "\\" : "/";
                for (int i = 1; i < steps; i++)
                    writeText(c, (int)round(r1 + (double)dr * i / steps),
                                 (int)round(c1 + (double)dc * i / steps), pen);
            }
    // 2) weights
    double t = sampleLayout ? 0.5 : 0.3;
    for (int u = 1; u <= vertices; u++)
        for (int v = u + 1; v <= vertices; v++) {
            if (!graph[u][v]) continue;
            int r1, c1, r2, c2;
            position(u, r1, c1);
            position(v, r2, c2);
            writeText(c, (int)round(r1 + (r2 - r1) * t), (int)round(c1 + (c2 - c1) * t),
                      " " + to_string(graph[u][v]) + " ");
        }
    // 3) vertices
    for (int v = 1; v <= vertices; v++) {
        int r, col;
        position(v, r, col);
        string label = nodeLabel(v, v == current, visited[v]);
        writeText(c, r, col - (int)label.size() / 2, label);
    }
    printCanvas(c);
}

void clearGraph(int n) {
    vertices = n;
    sampleLayout = false;
    for (int i = 0; i <= MAX; i++)
        for (int j = 0; j <= MAX; j++) graph[i][j] = 0;
}

void addEdge(int u, int v, int w) {
    graph[u][v] = w;
    graph[v][u] = w;      // undirected graph
}

void showGraph() {
    bool visited[MAX + 1] = {false};
    int mark[MAX + 1][MAX + 1] = {{0}};
    drawGraph(visited, 0, mark);
    cout << "\nAdjacency List  (neighbour:weight)\n";
    for (int u = 1; u <= vertices; u++) {
        cout << u << " -> ";
        for (int v = 1; v <= vertices; v++)
            if (graph[u][v]) cout << v << ":" << graph[u][v] << "  ";
        cout << "\n";
    }
}

// Breadth First Search: uses a queue (First In, First Out)
void bfs(int start) {
    bool visited[MAX + 1] = {false};
    int mark[MAX + 1][MAX + 1] = {{0}};
    vector<int> q, order;
    q.push_back(start);
    visited[start] = true;
    cout << "\n--- BFS from " << start << " ---\n";
    while (!q.empty()) {
        int u = q.front();
        q.erase(q.begin());
        order.push_back(u);
        for (int v = 1; v <= vertices; v++)
            if (graph[u][v] && !visited[v]) {
                visited[v] = true;
                q.push_back(v);
                mark[min(u, v)][max(u, v)] = 1;     // edge used to reach v
            }
        bool done[MAX + 1] = {false};
        for (size_t i = 0; i < order.size(); i++) done[order[i]] = true;
        cout << "\nVisit " << u << "   (# = edge used by BFS)";
        drawGraph(done, u, mark);
        printList("Queue: ", q);
        cout << "\n";
        printLegend();
        pauseStep();
    }
    printList("BFS order: ", order);
    cout << "\n";
}

// Depth First Search: goes deep first, then backtracks (recursion = stack)
void dfsVisit(int u, bool visited[], int mark[MAX + 1][MAX + 1],
              vector<int> &path, vector<int> &order) {
    visited[u] = true;
    path.push_back(u);
    order.push_back(u);
    cout << "\nVisit " << u << "   (# = edge used by DFS)";
    drawGraph(visited, u, mark);
    printList("Stack: ", path);
    cout << "\n";
    printLegend();
    pauseStep();
    for (int v = 1; v <= vertices; v++)
        if (graph[u][v] && !visited[v]) {
            mark[min(u, v)][max(u, v)] = 1;
            dfsVisit(v, visited, mark, path, order);
        }
    path.pop_back();
    cout << "Finish " << u << ", backtrack.  ";
    printList("Stack: ", path);
    cout << "\n";
}

void dfs(int start) {
    bool visited[MAX + 1] = {false};
    int mark[MAX + 1][MAX + 1] = {{0}};
    vector<int> path, order;
    cout << "\n--- DFS from " << start << " ---\n";
    dfsVisit(start, visited, mark, path, order);
    printList("DFS order: ", order);
    cout << "\n";
}

// ---------- Kruskal's Minimum Spanning Tree ----------
struct Edge { int u, v, w; };

bool lighter(const Edge &a, const Edge &b) { return a.w < b.w; }

int findRoot(int parent[], int x) {
    while (parent[x] != x) x = parent[x];
    return x;
}

void kruskal() {
    vector<Edge> edges;
    for (int u = 1; u <= vertices; u++)
        for (int v = u + 1; v <= vertices; v++)
            if (graph[u][v]) edges.push_back(Edge{u, v, graph[u][v]});
    stable_sort(edges.begin(), edges.end(), lighter);   // smallest weight first

    int parent[MAX + 1];
    for (int i = 1; i <= vertices; i++) parent[i] = i;

    int total = 0, chosen = 0;
    int mark[MAX + 1][MAX + 1] = {{0}};
    bool joined[MAX + 1] = {false};
    cout << "\n--- Kruskal's Algorithm ---   (? = checking, # = in the tree)\n";
    for (size_t i = 0; i < edges.size() && chosen < vertices - 1; i++) {
        Edge e = edges[i];
        int a = findRoot(parent, e.u);
        int b = findRoot(parent, e.v);
        cout << "\nChecking edge " << e.u << "-" << e.v << " (weight " << e.w << ")";
        mark[e.u][e.v] = 2;
        drawGraph(joined, 0, mark);
        mark[e.u][e.v] = 0;
        cout << "Edge " << e.u << "-" << e.v << " : ";
        if (a != b) {
            parent[a] = b;          // join the two groups
            total += e.w;
            chosen++;
            mark[e.u][e.v] = 1;
            joined[e.u] = joined[e.v] = true;
            cout << "ACCEPTED\n";
        } else cout << "REJECTED (makes a cycle)\n";
        pauseStep();
    }
    cout << "\nResult (# = chosen edges)";
    drawGraph(joined, 0, mark);
    if (chosen == vertices - 1) cout << "Minimum total weight = " << total << "\n";
    else cout << "Graph is not connected, so there is no spanning tree.\n";
}

// ====================== MENUS ======================
void treeMenu() {
    Node *root = nullptr;
    cout << "\n1. Use sample tree\n2. Enter my own values\n";
    if (readInt("Choice: ", 1, 2) == 1) {
        int sample[] = {50, 30, 70, 20, 40, 60, 80};
        for (int i = 0; i < 7; i++) root = insertNode(root, sample[i]);
    } else {
        int n = readInt("How many values (1-30)? ", 1, 30);
        for (int i = 1; i <= n; i++)
            root = insertNode(root, readInt("Value " + to_string(i) + ": ", -9999, 9999));
    }

    int choice;
    do {
        cout << "\n======== TREE MENU ========\n"
             << "1. Draw tree\n2. Preorder (DFS)\n3. Inorder (DFS)\n"
             << "4. Postorder (DFS)\n5. Level order (BFS)\n6. Search a value\n"
             << "7. Height\n8. Insert a value\n0. Back\n";
        choice = readInt("Choice: ", 0, 8);
        cout << "\n";
        vector<int> order;
        switch (choice) {
            case 1: drawTree(root); break;
            case 2: preorder(root, order); animateTree(root, "Preorder", order); break;
            case 3: inorder(root, order); animateTree(root, "Inorder", order); break;
            case 4: postorder(root, order); animateTree(root, "Postorder", order); break;
            case 5: levelOrder(root, order); animateTree(root, "Level-order (BFS)", order); break;
            case 6: searchTree(root, readInt("Value to find: ", -9999, 9999)); break;
            case 7: cout << "Height (number of levels) = " << height(root) << "\n"; break;
            case 8:
                root = insertNode(root, readInt("New value: ", -9999, 9999));
                drawTree(root);
                break;
        }
    } while (choice != 0);
    deleteTree(root);
}

void buildGraph() {
    cout << "\n1. Use sample graph\n2. Enter my own graph\n";
    if (readInt("Choice: ", 1, 2) == 1) {
        clearGraph(6);
        sampleLayout = true;
        addEdge(1, 2, 4); addEdge(1, 3, 2); addEdge(2, 3, 1); addEdge(2, 4, 5);
        addEdge(3, 5, 8); addEdge(4, 5, 3); addEdge(4, 6, 6); addEdge(5, 6, 7);
        return;
    }
    clearGraph(readInt("Number of vertices (2-20): ", 2, MAX));
    int maxEdges = vertices * (vertices - 1) / 2;
    int e = readInt("Number of edges: ", 0, maxEdges);
    for (int i = 1; i <= e; i++) {
        cout << "Edge " << i << "\n";
        int u = readInt("  From vertex: ", 1, vertices);
        int v = readInt("  To vertex  : ", 1, vertices);
        if (u == v || graph[u][v]) {
            cout << "  Self-loop or repeated edge. Enter it again.\n";
            i--;
            continue;
        }
        addEdge(u, v, readInt("  Weight     : ", 1, 9999));
    }
}

void graphMenu() {
    buildGraph();
    showGraph();
    int choice;
    do {
        cout << "\n======== GRAPH MENU ========\n"
             << "1. Show graph\n2. BFS\n3. DFS\n4. Kruskal's MST\n0. Back\n";
        choice = readInt("Choice: ", 0, 4);
        switch (choice) {
            case 1: showGraph(); break;
            case 2: bfs(readInt("Start vertex: ", 1, vertices)); break;
            case 3: dfs(readInt("Start vertex: ", 1, vertices)); break;
            case 4: kruskal(); break;
        }
    } while (choice != 0);
}

int main() {
    int choice;
    cout << "Show animations step by step?\n1. Yes, wait for Enter\n0. No, show all at once\n";
    stepMode = readInt("Choice: ", 0, 1) == 1;
    do {
        cout << "\n===== TREES AND GRAPHS =====\n"
             << "1. Tree algorithms\n2. Graph algorithms\n0. Exit\n";
        choice = readInt("Choice: ", 0, 2);
        if (choice == 1) treeMenu();
        else if (choice == 2) graphMenu();
    } while (choice != 0);
    cout << "Goodbye!\n";
    return 0;
}
