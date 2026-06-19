/**
 * ============================================================================
 * Project: Smart Museum Collection & Visitor Experience Management System
 * Course: B.Tech Semester-II Data Structures & Algorithms Project
 * Language: C++ (Standard C++11)
 *
 * This system implements a comprehensive management and visitor engagement
 * platform for museums. It covers ten mandatory DSA concepts: Hashing, Stacks,
 * Queues, BSTs, Linear/Binary Searching, Bubble/Selection/STL Sorting, Graphs,
 * BFS, DFS, and File Handling.
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <chrono>

using namespace std;

// ============================================================================
// OOP Requirement 1: Artifact Class
// Encapsulates details of a museum artifact.
// ============================================================================
class Artifact {
private:
    int id;
    string name;
    string category;
    int age; // in years
    int visitorCount;

public:
    // Constructors
    Artifact() : id(0), name(""), category(""), age(0), visitorCount(0) {}
    Artifact(int id, string name, string category, int age, int visitorCount)
        : id(id), name(name), category(category), age(age), visitorCount(visitorCount) {}

    // Getters and Setters
    int getId() const { return id; }
    void setId(int newId) { id = newId; }

    string getName() const { return name; }
    void setName(const string& newName) { name = newName; }

    string getCategory() const { return category; }
    void setCategory(const string& newCat) { category = newCat; }

    int getAge() const { return age; }
    void setAge(int newAge) { age = newAge; }

    int getVisitorCount() const { return visitorCount; }
    void setVisitorCount(int count) { visitorCount = count; }
    void incrementVisitorCount(int amount = 1) { visitorCount += amount; }

    // Print Artifact in a tabular layout row
    void display() const {
        cout << "| " << setw(8) << id 
             << " | " << setw(22) << left << (name.length() > 20 ? name.substr(0, 17) + "..." : name)
             << " | " << setw(18) << left << (category.length() > 16 ? category.substr(0, 13) + "..." : category)
             << " | " << setw(8) << right << age 
             << " | " << setw(14) << right << visitorCount << " |" << endl;
    }
};

// ============================================================================
// OOP Requirement 2: Visitor Class
// Encapsulates visitor request details for queue processing.
// ============================================================================
class Visitor {
private:
    string name;
    string requestDetails;
    int priority; // 1 = Normal, 2 = VIP

public:
    Visitor() : name(""), requestDetails(""), priority(1) {}
    Visitor(string name, string requestDetails, int priority = 1)
        : name(name), requestDetails(requestDetails), priority(priority) {}

    string getName() const { return name; }
    string getRequestDetails() const { return requestDetails; }
    int getPriority() const { return priority; }

    void display() const {
        cout << "Visitor: " << setw(15) << left << name 
             << " | Request: " << setw(30) << left << requestDetails 
             << " | Priority: " << (priority == 2 ? "VIP" : "Normal") << endl;
    }
};

// ============================================================================
// OOP Requirement 4: BSTNode Class
// Node structure representing binary search tree structure.
// ============================================================================
class BSTNode {
public:
    Artifact data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(Artifact art) : data(art), left(NULL), right(NULL) {}
};

// ============================================================================
// OOP Requirement 5: GraphManager Class
// Manages spatial relationships and exhibit traversals in the museum.
// ============================================================================
class GraphManager {
private:
    // Adjacency list mapping Exhibit/Artifact ID to connected IDs
    unordered_map<int, vector<int>> adjList;

public:
    GraphManager() {}

    // Add bidirectional edge between two exhibits
    // Time Complexity: O(1) average
    void addEdge(int u, int v, bool bidirectional = true) {
        adjList[u].push_back(v);
        if (bidirectional) {
            adjList[v].push_back(u);
        }
    }

    const unordered_map<int, vector<int>>& getAdjList() const { return adjList; }
    void clear() { adjList.clear(); }
    bool hasExhibit(int id) const { return adjList.find(id) != adjList.end(); }

    // Breadth First Search (BFS) Traversal
    // Time Complexity: O(V + E), Space Complexity: O(V)
    void bfs(int startId, const unordered_map<int, Artifact>& lookupMap) {
        if (adjList.find(startId) == adjList.end()) {
            cout << "\n[!] Exhibit ID " << startId << " has no spatial connections." << endl;
            return;
        }

        unordered_map<int, bool> visited;
        queue<int> q;

        visited[startId] = true;
        q.push(startId);

        cout << "\n--------------------------------------------------" << endl;
        cout << "  BFS EXHIBIT TRAVERSAL ROUTE (Starting: ID " << startId << ")" << endl;
        cout << "--------------------------------------------------" << endl;

        int step = 1;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            auto it = lookupMap.find(curr);
            string name = (it != lookupMap.end()) ? it->second.getName() : "Unknown Exhibit";

            cout << " [" << step++ << "] Exhibit ID " << curr << " -> \"" << name << "\"" << endl;

            for (int neighbor : adjList[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << "--------------------------------------------------" << endl;
    }

    // Depth First Search (DFS) Traversal Helper
    void dfsHelper(int curr, unordered_map<int, bool>& visited, int& step, const unordered_map<int, Artifact>& lookupMap) {
        visited[curr] = true;
        
        auto it = lookupMap.find(curr);
        string name = (it != lookupMap.end()) ? it->second.getName() : "Unknown Exhibit";

        cout << " [" << step++ << "] Exhibit ID " << curr << " -> \"" << name << "\"" << endl;

        for (int neighbor : adjList[curr]) {
            if (!visited[neighbor]) {
                dfsHelper(neighbor, visited, step, lookupMap);
            }
        }
    }

    // Depth First Search (DFS) Traversal
    // Time Complexity: O(V + E), Space Complexity: O(V)
    void dfs(int startId, const unordered_map<int, Artifact>& lookupMap) {
        if (adjList.find(startId) == adjList.end()) {
            cout << "\n[!] Exhibit ID " << startId << " has no spatial connections." << endl;
            return;
        }

        unordered_map<int, bool> visited;
        cout << "\n--------------------------------------------------" << endl;
        cout << "  DFS EXHIBIT RELATIONSHIP PATH (Starting: ID " << startId << ")" << endl;
        cout << "--------------------------------------------------" << endl;

        int step = 1;
        dfsHelper(startId, visited, step, lookupMap);
        cout << "--------------------------------------------------" << endl;
    }

    // Print all layout connections
    void displayLayout(const unordered_map<int, Artifact>& lookupMap) {
        if (adjList.empty()) {
            cout << "\n[!] No exhibit connections established yet." << endl;
            return;
        }

        cout << "\n==================================================" << endl;
        cout << "           MUSEUM EXHIBIT SPATIAL CONNECTIONS     " << endl;
        cout << "==================================================" << endl;
        for (const auto& pair : adjList) {
            int u = pair.first;
            auto itU = lookupMap.find(u);
            string nameU = (itU != lookupMap.end()) ? itU->second.getName() : "Unknown";

            cout << "ID " << u << " (" << nameU << ") is connected to:" << endl;
            for (int v : pair.second) {
                auto itV = lookupMap.find(v);
                string nameV = (itV != lookupMap.end()) ? itV->second.getName() : "Unknown";
                cout << "   -> ID " << v << " (" << nameV << ")" << endl;
            }
        }
        cout << "==================================================" << endl;
    }
};

// ============================================================================
// Undo Stack Record Structure
// Maintains transactions for undo operations.
// ============================================================================
enum ActionType { ACTION_ADD, ACTION_UPDATE, ACTION_DELETE };

struct HistoryRecord {
    ActionType action;
    Artifact oldState; // Saved state before modification (for undo delete/update)
    Artifact newState; // New state (for undo add/update)

    string getDescription() const {
        switch (action) {
            case ACTION_ADD:
                return "Added Artifact (ID: " + to_string(newState.getId()) + ", Name: " + newState.getName() + ")";
            case ACTION_UPDATE:
                return "Updated Artifact (ID: " + to_string(newState.getId()) + ", Name: " + newState.getName() + ")";
            case ACTION_DELETE:
                return "Deleted Artifact (ID: " + to_string(oldState.getId()) + ", Name: " + oldState.getName() + ")";
        }
        return "Unknown Action";
    }
};

// ============================================================================
// OOP Requirement 3: MuseumManager Class
// Coordinates all data structures, operational logic, and file handling.
// ============================================================================
class MuseumManager {
private:
    BSTNode* bstRoot;                                // Concept 4: BST for database operations
    unordered_map<int, Artifact> artifactMap;        // Concept 1: Hashing for O(1) lookups
    queue<Visitor> requestQueue;                     // Concept 3: Queue for Visitor Requests
    stack<HistoryRecord> historyStack;               // Concept 2: Stack for Undo history
    GraphManager exhibitGraph;                       // Concept 7: Graph for exhibit pathways
    int processedRequestsCount;

    // --- BST Internal Helper Functions ---
    // Time Complexity: O(log N) average, O(N) worst case
    BSTNode* insertBST(BSTNode* root, Artifact art) {
        if (root == NULL) {
            return new BSTNode(art);
        }
        if (art.getId() < root->data.getId()) {
            root->left = insertBST(root->left, art);
        } else {
            root->right = insertBST(root->right, art);
        }
        return root;
    }

    // Time Complexity: O(log N) average, O(N) worst case
    BSTNode* searchBST(BSTNode* root, int id) const {
        if (root == NULL || root->data.getId() == id) {
            return root;
        }
        if (id < root->data.getId()) {
            return searchBST(root->left, id);
        }
        return searchBST(root->right, id);
    }

    // Time Complexity: O(log N) average, O(N) worst case
    BSTNode* findMin(BSTNode* root) const {
        while (root && root->left != NULL) {
            root = root->left;
        }
        return root;
    }

    // Time Complexity: O(log N) average, O(N) worst case
    BSTNode* deleteBST(BSTNode* root, int id, bool& success) {
        if (root == NULL) {
            success = false;
            return NULL;
        }
        if (id < root->data.getId()) {
            root->left = deleteBST(root->left, id, success);
        } else if (id > root->data.getId()) {
            root->right = deleteBST(root->right, id, success);
        } else {
            success = true;
            if (root->left == NULL) {
                BSTNode* temp = root->right;
                delete root;
                return temp;
            } else if (root->right == NULL) {
                BSTNode* temp = root->left;
                delete root;
                return temp;
            }
            BSTNode* temp = findMin(root->right);
            root->data = temp->data;
            bool dummy;
            root->right = deleteBST(root->right, temp->data.getId(), dummy);
        }
        return root;
    }

    void clearBST(BSTNode* root) {
        if (root == NULL) return;
        clearBST(root->left);
        clearBST(root->right);
        delete root;
    }

    // BST Traversal Output Helpers
    void inorderHelper(BSTNode* root) const {
        if (root == NULL) return;
        inorderHelper(root->left);
        root->data.display();
        inorderHelper(root->right);
    }

    void preorderHelper(BSTNode* root) const {
        if (root == NULL) return;
        root->data.display();
        preorderHelper(root->left);
        preorderHelper(root->right);
    }

    void postorderHelper(BSTNode* root) const {
        if (root == NULL) return;
        postorderHelper(root->left);
        postorderHelper(root->right);
        root->data.display();
    }

public:
    // Constructor with default data initialization
    MuseumManager() : bstRoot(NULL), processedRequestsCount(0) {
        initializeSampleData();
    }

    ~MuseumManager() {
        clearBST(bstRoot);
    }

    // Initialize museum with realistic sample data
    void initializeSampleData() {
        vector<Artifact> sampleArtifacts = {
            Artifact(101, "Mona Lisa Copy", "Painting", 520, 1500),
            Artifact(103, "Rosetta Stone Replica", "Inscribed Slab", 2200, 850),
            Artifact(102, "Egyptian Mummy", "Ancient Remains", 3100, 2400),
            Artifact(105, "T-Rex Fossil", "Paleontology", 65000000, 3200),
            Artifact(104, "Viking Ship Model", "Maritime History", 1100, 620)
        };

        for (const auto& a : sampleArtifacts) {
            addArtifactDirect(a);
        }

        // Build default graph connections
        exhibitGraph.addEdge(101, 102);
        exhibitGraph.addEdge(102, 103);
        exhibitGraph.addEdge(103, 104);
        exhibitGraph.addEdge(104, 105);
        exhibitGraph.addEdge(105, 101); // Circle layout

        // Enqueue sample visitor requests
        requestQueue.push(Visitor("John Doe", "Audio Guide (Egyptian Section)", 1));
        requestQueue.push(Visitor("Alice Smith", "VIP Guided Tour Request", 2));
        requestQueue.push(Visitor("Bob Johnson", "T-Rex Photography Permission", 1));
    }

    // Direct addition of artifacts (bypassing history log for initial setup/load)
    void addArtifactDirect(Artifact art) {
        artifactMap[art.getId()] = art;
        bstRoot = insertBST(bstRoot, art);
    }

    // 1. Add Artifact
    // Time Complexity: O(log N) average to insert in BST, O(1) for Hash map
    void addArtifact(int id, string name, string cat, int age, int count) {
        if (artifactMap.find(id) != artifactMap.end()) {
            cout << "\n[!] Error: Artifact with ID " << id << " already exists." << endl;
            return;
        }

        Artifact art(id, name, cat, age, count);
        artifactMap[id] = art;
        bstRoot = insertBST(bstRoot, art);

        // Track action on Undo Stack
        HistoryRecord record = { ACTION_ADD, Artifact(), art };
        historyStack.push(record);

        cout << "\n[*] Artifact \"" << name << "\" added successfully." << endl;
    }

    // 2. Display All Artifacts (BST Inorder)
    void displayAll() const {
        if (artifactMap.empty()) {
            cout << "\n[!] Museum collection is currently empty." << endl;
            return;
        }
        printTableHeaders();
        inorderHelper(bstRoot);
        printTableFooters();
    }

    // 3. Search Artifact via BST
    // Time Complexity: O(log N) average, Space Complexity: O(log N) recursive call stack
    void searchBSTInteractive(int id) const {
        auto start = chrono::high_resolution_clock::now();
        BSTNode* node = searchBST(bstRoot, id);
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = end - start;

        if (node != NULL) {
            cout << "\n[*] Artifact Found in BST (Lookup time: " << elapsed.count() << " microseconds):" << endl;
            printTableHeaders();
            node->data.display();
            printTableFooters();
        } else {
            cout << "\n[!] Artifact ID " << id << " not found in BST database." << endl;
        }
    }

    // 4. Update Artifact details
    // Time Complexity: O(log N) to find BST node, O(1) for hash map edit
    void updateArtifact(int id, string name, string cat, int age, int count) {
        auto it = artifactMap.find(id);
        if (it == artifactMap.end()) {
            cout << "\n[!] Error: Artifact ID " << id << " not found." << endl;
            return;
        }

        Artifact oldState = it->second;
        Artifact newState(id, name, cat, age, count);

        // Update Map & BST In-place
        artifactMap[id] = newState;
        BSTNode* node = searchBST(bstRoot, id);
        if (node != NULL) {
            node->data = newState;
        }

        // Push History
        HistoryRecord record = { ACTION_UPDATE, oldState, newState };
        historyStack.push(record);

        cout << "\n[*] Artifact ID " << id << " updated successfully." << endl;
    }

    // 5. Delete Artifact from BST and Map
    // Time Complexity: O(log N) to remove from BST, O(1) to delete from Map
    void deleteArtifact(int id) {
        auto it = artifactMap.find(id);
        if (it == artifactMap.end()) {
            cout << "\n[!] Error: Artifact ID " << id << " not found." << endl;
            return;
        }

        Artifact oldState = it->second;
        bool success = false;
        bstRoot = deleteBST(bstRoot, id, success);

        if (success) {
            artifactMap.erase(id);
            // Push History
            HistoryRecord record = { ACTION_DELETE, oldState, Artifact() };
            historyStack.push(record);
            cout << "\n[*] Artifact ID " << id << " successfully deleted." << endl;
        } else {
            cout << "\n[!] Error: Failed to remove artifact from database structure." << endl;
        }
    }

    // 6. BST Traversals
    void runBSTTraversal(int type) const {
        if (bstRoot == NULL) {
            cout << "\n[!] Tree is empty." << endl;
            return;
        }
        printTableHeaders();
        if (type == 1) inorderHelper(bstRoot);
        else if (type == 2) preorderHelper(bstRoot);
        else if (type == 3) postorderHelper(bstRoot);
        printTableFooters();
    }

    // 7. Hash Lookup
    // Time Complexity: O(1) average lookup
    void hashLookup(int id) const {
        auto start = chrono::high_resolution_clock::now();
        auto it = artifactMap.find(id);
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = end - start;

        if (it != artifactMap.end()) {
            cout << "\n[*] Fast Hash Lookup O(1) Successful! (Lookup time: " 
                 << elapsed.count() << " microseconds):" << endl;
            printTableHeaders();
            it->second.display();
            printTableFooters();
        } else {
            cout << "\n[!] Artifact ID " << id << " not found in Hash index." << endl;
        }
    }

    // 8. Add Visitor Request
    // Time Complexity: O(1) enqueue
    void addVisitorRequest(string name, string req, int priority) {
        Visitor v(name, req, priority);
        requestQueue.push(v);
        cout << "\n[*] Visitor request submitted to Queue." << endl;
    }

    // 9. Process Visitor Request (FIFO)
    // Time Complexity: O(1) dequeue
    void processVisitorRequest() {
        if (requestQueue.empty()) {
            cout << "\n[!] No active visitor requests in the queue." << endl;
            return;
        }

        Visitor current = requestQueue.front();
        requestQueue.pop();
        processedRequestsCount++;

        cout << "\n==============================================" << endl;
        cout << "          PROCESSING VISITOR REQUEST          " << endl;
        cout << "==============================================" << endl;
        current.display();
        cout << "[*] Request processed and cleared from queue." << endl;
        cout << "==============================================" << endl;
    }

    // 10. Show Update History
    // Time Complexity: O(K) where K is size of history stack
    void showHistory() const {
        if (historyStack.empty()) {
            cout << "\n[!] No transaction history recorded yet." << endl;
            return;
        }

        stack<HistoryRecord> tempStack = historyStack;
        cout << "\n==============================================" << endl;
        cout << "        MUSEUM DATABASE UPDATE HISTORY        " << endl;
        cout << "==============================================" << endl;
        int index = 1;
        while (!tempStack.empty()) {
            cout << " [" << index++ << "] " << tempStack.top().getDescription() << endl;
            tempStack.pop();
        }
        cout << "==============================================" << endl;
    }

    // 11. Undo Last Update
    // Time Complexity: O(log N) average, reverses transactions
    void undoLastUpdate() {
        if (historyStack.empty()) {
            cout << "\n[!] No updates available to undo." << endl;
            return;
        }

        HistoryRecord lastAction = historyStack.top();
        historyStack.pop();

        if (lastAction.action == ACTION_ADD) {
            // Undo Add -> Delete the added item
            bool success = false;
            bstRoot = deleteBST(bstRoot, lastAction.newState.getId(), success);
            artifactMap.erase(lastAction.newState.getId());
            cout << "\n[*] Undo Complete: Removed added Artifact (ID: " << lastAction.newState.getId() << ")" << endl;
        } 
        else if (lastAction.action == ACTION_DELETE) {
            // Undo Delete -> Insert it back
            addArtifactDirect(lastAction.oldState);
            cout << "\n[*] Undo Complete: Restored deleted Artifact (ID: " << lastAction.oldState.getId() << ")" << endl;
        } 
        else if (lastAction.action == ACTION_UPDATE) {
            // Undo Update -> Revert details back
            artifactMap[lastAction.oldState.getId()] = lastAction.oldState;
            BSTNode* node = searchBST(bstRoot, lastAction.oldState.getId());
            if (node != NULL) {
                node->data = lastAction.oldState;
            }
            cout << "\n[*] Undo Complete: Restored original state of Artifact (ID: " << lastAction.oldState.getId() << ")" << endl;
        }
    }

    // Get a temporary vector copy for sorting and linear/binary searching
    vector<Artifact> getArtifactVector() const {
        vector<Artifact> list;
        for (const auto& pair : artifactMap) {
            list.push_back(pair.second);
        }
        return list;
    }

    // 12. Sort Exhibits (Bubble, Selection, STL Sort)
    // Ranks exhibits based on visitor counts
    void sortExhibits(int choice) const {
        vector<Artifact> list = getArtifactVector();
        if (list.empty()) {
            cout << "\n[!] No exhibits to sort." << endl;
            return;
        }

        auto start = chrono::high_resolution_clock::now();
        if (choice == 1) {
            // Bubble Sort - Time Complexity: O(N^2)
            int n = list.size();
            for (int i = 0; i < n - 1; ++i) {
                for (int j = 0; j < n - i - 1; ++j) {
                    if (list[j].getVisitorCount() < list[j + 1].getVisitorCount()) {
                        swap(list[j], list[j + 1]);
                    }
                }
            }
            cout << "\n[*] Exhibits sorted using Bubble Sort - O(N^2)." << endl;
        } 
        else if (choice == 2) {
            // Selection Sort - Time Complexity: O(N^2)
            int n = list.size();
            for (int i = 0; i < n - 1; ++i) {
                int maxIdx = i;
                for (int j = i + 1; j < n; ++j) {
                    if (list[j].getVisitorCount() > list[maxIdx].getVisitorCount()) {
                        maxIdx = j;
                    }
                }
                if (maxIdx != i) {
                    swap(list[i], list[maxIdx]);
                }
            }
            cout << "\n[*] Exhibits sorted using Selection Sort - O(N^2)." << endl;
        } 
        else if (choice == 3) {
            // STL Sort - Time Complexity: O(N log N) (Introsort)
            sort(list.begin(), list.end(), [](const Artifact& a, const Artifact& b) {
                return a.getVisitorCount() > b.getVisitorCount();
            });
            cout << "\n[*] Exhibits sorted using STL Sort - O(N log N)." << endl;
        }

        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = end - start;
        cout << "[*] Sorting completion time: " << elapsed.count() << " microseconds." << endl;

        cout << "\n==========================================================================" << endl;
        cout << "                 EXHIBITS RANKED BY VISITOR COUNT                         " << endl;
        cout << "==========================================================================" << endl;
        printTableHeaders();
        for (const auto& a : list) {
            a.display();
        }
        printTableFooters();
    }

    // 13. Linear Search
    // Time Complexity: O(N)
    void linearSearch(int id) const {
        vector<Artifact> list = getArtifactVector();
        auto start = chrono::high_resolution_clock::now();

        int index = -1;
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i].getId() == id) {
                index = static_cast<int>(i);
                break;
            }
        }
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = end - start;

        if (index != -1) {
            cout << "\n[*] Artifact found via Linear Search (Time: " << elapsed.count() << " microseconds):" << endl;
            printTableHeaders();
            list[index].display();
            printTableFooters();
        } else {
            cout << "\n[!] Artifact ID " << id << " not found in sequential search." << endl;
        }
    }

    // 14. Binary Search
    // Time Complexity: O(N log N) for initial sorting + O(log N) for search
    void binarySearch(int id) const {
        vector<Artifact> list = getArtifactVector();
        
        // Binary search requires pre-sorted arrays
        sort(list.begin(), list.end(), [](const Artifact& a, const Artifact& b) {
            return a.getId() < b.getId();
        });

        auto start = chrono::high_resolution_clock::now();
        int low = 0;
        int high = list.size() - 1;
        int index = -1;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (list[mid].getId() == id) {
                index = mid;
                break;
            } else if (list[mid].getId() < id) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = end - start;

        if (index != -1) {
            cout << "\n[*] Artifact found via Binary Search (Time: " << elapsed.count() << " microseconds):" << endl;
            printTableHeaders();
            list[index].display();
            printTableFooters();
        } else {
            cout << "\n[!] Artifact ID " << id << " not found in binary search range." << endl;
        }
    }

    // 15. Create Exhibit Connection (Graph)
    void connectExhibits(int u, int v) {
        if (artifactMap.find(u) == artifactMap.end() || artifactMap.find(v) == artifactMap.end()) {
            cout << "\n[!] Error: Both exhibit IDs must exist in the database first." << endl;
            return;
        }
        exhibitGraph.addEdge(u, v);
        cout << "\n[*] Exhibit ID " << u << " and ID " << v << " are now connected." << endl;
    }

    // 16. BFS
    void runBFS(int startId) {
        exhibitGraph.bfs(startId, artifactMap);
    }

    // 17. DFS
    void runDFS(int startId) {
        exhibitGraph.dfs(startId, artifactMap);
    }

    // Graph Visual display helper
    void displaySpatialConnections() const {
        // Const-cast bypass to display the connections matching const spec
        const_cast<GraphManager&>(exhibitGraph).displayLayout(artifactMap);
    }

    // 18. Museum Analytics
    void showAnalytics() const {
        if (artifactMap.empty()) {
            cout << "\n[!] Database contains no artifacts to compute analytics." << endl;
            return;
        }

        int totalArtifacts = artifactMap.size();
        long long totalVisitors = 0;
        Artifact mostPopular = artifactMap.begin()->second;
        Artifact leastPopular = artifactMap.begin()->second;

        for (const auto& pair : artifactMap) {
            const Artifact& a = pair.second;
            totalVisitors += a.getVisitorCount();
            if (a.getVisitorCount() > mostPopular.getVisitorCount()) {
                mostPopular = a;
            }
            if (a.getVisitorCount() < leastPopular.getVisitorCount()) {
                leastPopular = a;
            }
        }

        double averageVisitorCount = static_cast<double>(totalVisitors) / totalArtifacts;

        cout << "\n==================================================" << endl;
        cout << "         MUSEUM VISITATION & PERFORMANCE ANALYTICS" << endl;
        cout << "==================================================" << endl;
        cout << " Total Artifacts in Collection : " << totalArtifacts << endl;
        cout << " Most Popular Exhibit          : ID " << mostPopular.getId() 
             << " - \"" << mostPopular.getName() << "\" (" 
             << mostPopular.getVisitorCount() << " views)" << endl;
        cout << " Least Popular Exhibit         : ID " << leastPopular.getId() 
             << " - \"" << leastPopular.getName() << "\" (" 
             << leastPopular.getVisitorCount() << " views)" << endl;
        cout << " Average Visitor Count / Exhibit: " << fixed << setprecision(2) << averageVisitorCount << endl;
        cout << " Total Visitor Requests Processed: " << processedRequestsCount << endl;
        cout << " Queue Size (Remaining Requests): " << requestQueue.size() << endl;
        cout << "==================================================" << endl;
    }

    // 19. Save Data (File Handling)
    // Time Complexity: O(N + Q + E)
    void saveData(const string& filename) const {
        ofstream file(filename);
        if (!file) {
            cout << "\n[!] Error: Unable to open file \"" << filename << "\" for writing." << endl;
            return;
        }

        // Save Artifacts section
        file << "[ARTIFACTS]\n";
        for (const auto& p : artifactMap) {
            file << p.second.getId() << "|" 
                 << p.second.getName() << "|" 
                 << p.second.getCategory() << "|" 
                 << p.second.getAge() << "|" 
                 << p.second.getVisitorCount() << "\n";
        }

        // Save Requests section
        file << "[REQUESTS]\n";
        queue<Visitor> tempQueue = requestQueue;
        while (!tempQueue.empty()) {
            Visitor v = tempQueue.front();
            tempQueue.pop();
            file << v.getName() << "|" << v.getRequestDetails() << "|" << v.getPriority() << "\n";
        }

        // Save Analytics metadata
        file << "[METADATA]\n";
        file << processedRequestsCount << "\n";

        // Save Exhibit Graph edges
        file << "[GRAPH]\n";
        for (const auto& pair : exhibitGraph.getAdjList()) {
            int u = pair.first;
            for (int v : pair.second) {
                file << u << "|" << v << "\n";
            }
        }

        file.close();
        cout << "\n[*] Museum state successfully written and saved to \"" << filename << "\"." << endl;
    }

    // 20. Load Data (File Handling)
    // Time Complexity: O(N)
    void loadData(const string& filename) {
        ifstream file(filename);
        if (!file) {
            cout << "\n[!] Error: Unable to open file \"" << filename << "\" for reading." << endl;
            return;
        }

        // Clear existing state
        clearBST(bstRoot);
        bstRoot = NULL;
        artifactMap.clear();
        while (!requestQueue.empty()) {
            requestQueue.pop();
        }
        exhibitGraph.clear();
        while (!historyStack.empty()) {
            historyStack.pop();
        }

        string line;
        string section = "";

        while (getline(file, line)) {
            if (line.empty()) continue;

            if (line == "[ARTIFACTS]" || line == "[REQUESTS]" || line == "[METADATA]" || line == "[GRAPH]") {
                section = line;
                continue;
            }

            stringstream ss(line);
            try {
                if (section == "[ARTIFACTS]") {
                    string idS, name, cat, ageS, countS;
                    if (getline(ss, idS, '|') && getline(ss, name, '|') &&
                        getline(ss, cat, '|') && getline(ss, ageS, '|') && getline(ss, countS, '|')) {
                        addArtifactDirect(Artifact(stoi(idS), name, cat, stoi(ageS), stoi(countS)));
                    }
                } 
                else if (section == "[REQUESTS]") {
                    string name, req, prioS;
                    if (getline(ss, name, '|') && getline(ss, req, '|') && getline(ss, prioS, '|')) {
                        requestQueue.push(Visitor(name, req, stoi(prioS)));
                    }
                } 
                else if (section == "[METADATA]") {
                    processedRequestsCount = stoi(line);
                } 
                else if (section == "[GRAPH]") {
                    string uS, vS;
                    if (getline(ss, uS, '|') && getline(ss, vS, '|')) {
                        // Load unidirectional lines one by one.
                        exhibitGraph.addEdge(stoi(uS), stoi(vS), false);
                    }
                }
            } catch (const exception& e) {
                // Ignore parse errors on bad lines
            }
        }

        file.close();
        cout << "\n[*] Museum state successfully loaded from file \"" << filename << "\"." << endl;
    }

    // Helper utilities for tabular visualization
    static void printTableHeaders() {
        cout << "+" << string(74, '-') << "+" << endl;
        cout << "| " << setw(8) << right << "ID" 
             << " | " << setw(22) << left << "Artifact Name" 
             << " | " << setw(18) << left << "Category" 
             << " | " << setw(8) << right << "Age (Yr)" 
             << " | " << setw(14) << right << "Visitor Count" << " |" << endl;
        cout << "+" << string(74, '-') << "+" << endl;
    }

    static void printTableFooters() {
        cout << "+" << string(74, '-') << "+" << endl;
    }
};

// ============================================================================
// Input Validation Helper Functions
// Ensures console input is robust and doesn't trigger crash loops.
// ============================================================================
int readInteger(const string& msg) {
    int val;
    string input;
    while (true) {
        cout << msg;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> val) {
            char remaining;
            if (!(ss >> remaining)) {
                return val;
            }
        }
        cout << "[!] Invalid Input: Please enter an integer value." << endl;
    }
}

string readString(const string& msg) {
    string input;
    while (true) {
        cout << msg;
        getline(cin, input);
        bool hasContent = false;
        for (char c : input) {
            if (!isspace(c)) {
                hasContent = true;
                break;
            }
        }
        if (hasContent) {
            return input;
        }
        cout << "[!] Field cannot be empty. Please enter string characters." << endl;
    }
}

// ============================================================================
// Main Execution Loop & Menu Interface
// ============================================================================
int main() {
    MuseumManager manager;
    string filename = "museum_data.txt";
    int choice = 0;

    while (true) {
        cout << "\n============================================================" << endl;
        cout << "    SMART MUSEUM COLLECTION & VISITOR EXPERIENCE SYSTEM    " << endl;
        cout << "============================================================" << endl;
        cout << " 1.  Add Artifact                 12. Sort Exhibits (Rank)" << endl;
        cout << " 2.  Display All Artifacts        13. Linear Search Artifact" << endl;
        cout << " 3.  Search Artifact (BST)        14. Binary Search Artifact" << endl;
        cout << " 4.  Update Artifact              15. Create Exhibit Connection" << endl;
        cout << " 5.  Delete Artifact              16. BFS Traversal (Graph)" << endl;
        cout << " 6.  BST Traversal Options        17. DFS Traversal (Graph)" << endl;
        cout << " 7.  Hash Lookup (O(1))           18. Museum Analytics" << endl;
        cout << " 8.  Add Visitor Request          19. Save Data to File" << endl;
        cout << " 9.  Process Visitor Request      20. Load Data from File" << endl;
        cout << " 10. Show Update History          21. Exit" << endl;
        cout << " 11. Undo Last Update" << endl;
        cout << "============================================================" << endl;

        choice = readInteger("Enter Selection (1-21): ");

        if (choice == 21) {
            cout << "\n[*] Thank you for using the Smart Museum Management System. Exiting application..." << endl;
            break;
        }

        switch (choice) {
            case 1: {
                cout << "\n--- Add New Artifact ---" << endl;
                int id = readInteger("Enter Unique Artifact ID: ");
                string name = readString("Enter Artifact Name: ");
                string cat = readString("Enter Category: ");
                int age = readInteger("Enter Age (in years): ");
                int visits = readInteger("Enter Initial Visitor Count: ");
                manager.addArtifact(id, name, cat, age, visits);
                break;
            }
            case 2:
                cout << "\n--- Displaying Museum Database ---" << endl;
                manager.displayAll();
                break;

            case 3: {
                int id = readInteger("\nEnter Artifact ID to search (BST): ");
                manager.searchBSTInteractive(id);
                break;
            }
            case 4: {
                cout << "\n--- Update Artifact Details ---" << endl;
                int id = readInteger("Enter ID of Artifact to update: ");
                string name = readString("Enter New Name: ");
                string cat = readString("Enter New Category: ");
                int age = readInteger("Enter New Age: ");
                int visits = readInteger("Enter New Visitor Count: ");
                manager.updateArtifact(id, name, cat, age, visits);
                break;
            }
            case 5: {
                int id = readInteger("\nEnter ID of Artifact to delete: ");
                manager.deleteArtifact(id);
                break;
            }
            case 6: {
                cout << "\n--- BST Traversal Selection ---" << endl;
                cout << " 1. Inorder Traversal (Sorted by ID)" << endl;
                cout << " 2. Preorder Traversal" << endl;
                cout << " 3. Postorder Traversal" << endl;
                int sub = readInteger("Select Traversal Mode (1-3): ");
                if (sub >= 1 && sub <= 3) {
                    manager.runBSTTraversal(sub);
                } else {
                    cout << "[!] Invalid Selection." << endl;
                }
                break;
            }
            case 7: {
                int id = readInteger("\nEnter Artifact ID to lookup (Hash): ");
                manager.hashLookup(id);
                break;
            }
            case 8: {
                cout << "\n--- Add Visitor Request ---" << endl;
                string name = readString("Visitor Name: ");
                string req = readString("Requested Action: ");
                int priority = readInteger("Priority (1 = Normal, 2 = VIP): ");
                manager.addVisitorRequest(name, req, priority);
                break;
            }
            case 9:
                manager.processVisitorRequest();
                break;

            case 10:
                manager.showHistory();
                break;

            case 11:
                manager.undoLastUpdate();
                break;

            case 12: {
                cout << "\n--- Sort & Rank Exhibits ---" << endl;
                cout << " 1. Bubble Sort (Desc, O(N^2))" << endl;
                cout << " 2. Selection Sort (Desc, O(N^2))" << endl;
                cout << " 3. STL Sort (Desc, O(N log N))" << endl;
                int sub = readInteger("Select Sorting Algorithm (1-3): ");
                if (sub >= 1 && sub <= 3) {
                    manager.sortExhibits(sub);
                } else {
                    cout << "[!] Invalid Selection." << endl;
                }
                break;
            }
            case 13: {
                int id = readInteger("\nEnter ID to search (Linear Search): ");
                manager.linearSearch(id);
                break;
            }
            case 14: {
                int id = readInteger("\nEnter ID to search (Binary Search): ");
                manager.binarySearch(id);
                break;
            }
            case 15: {
                cout << "\n--- Create Exhibit Pathway Connection ---" << endl;
                int u = readInteger("Enter Source Exhibit ID: ");
                int v = readInteger("Enter Destination Exhibit ID: ");
                manager.connectExhibits(u, v);
                break;
            }
            case 16: {
                int id = readInteger("\nEnter Start Exhibit ID for BFS: ");
                manager.runBFS(id);
                break;
            }
            case 17: {
                int id = readInteger("\nEnter Start Exhibit ID for DFS: ");
                manager.runDFS(id);
                break;
            }
            case 18:
                manager.showAnalytics();
                break;

            case 19:
                manager.saveData(filename);
                break;

            case 20:
                manager.loadData(filename);
                break;

            default:
                cout << "[!] Invalid Selection. Enter a number between 1 and 21." << endl;
        }
    }

    return 0;
}
