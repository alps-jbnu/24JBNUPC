#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>

using namespace std;

// Function to perform topological sort
vector<int> topologicalSort(int N, vector<int>& difficulty, vector<vector<int>>& adjList) {
    vector<int> inDegree(N, 0);
    for (int i = 0; i < N; ++i) {
        for (int j : adjList[i]) {
            inDegree[j]++;
        }
    }
    
    // Priority queue to ensure the lowest difficulty task is chosen first
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    for (int i = 0; i < N; ++i) {
        if (inDegree[i] == 0) {
            pq.push({difficulty[i], i});
        }
    }
    
    vector<int> order;
    while (!pq.empty()) {
        int currDifficulty = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        order.push_back(u + 1);  // Converting 0-based index to 1-based
        
        for (int v : adjList[u]) {
            if (--inDegree[v] == 0) {
                pq.push({difficulty[v], v});
            }
        }
    }
    
    if (order.size() != N) {
        return {};  // Indicates that it's impossible to complete all tasks
    }
    
    return order;
}

int main() {
    int T;
    cin >> T;
    
    while (T--) {
        int N, M;
        cin >> N >> M;
        
        vector<int> difficulty(N);
        for (int i = 0; i < N; ++i) {
            cin >> difficulty[i];
        }
        
        vector<vector<int>> adjList(N);
        for (int i = 0; i < M; ++i) {
            string prereq;
            cin >> prereq;

            // Convert the 1-based task index to 0-based index
            int u = prereq[0] - '0';  // u as 1-based index
            int v = prereq[1] - '0';  // v as 1-based index
            if(u == 0) u = 10;
            if(v == 0) v = 10;
            
            // Check if the indices are within the valid range
            if (u < 1 || u > N || v < 1 || v > N) {
                cout << "Task index out of bounds in prerequisite" << endl;
                return 1;  // Exit with error code
            }

            adjList[u - 1].push_back(v - 1);  // Convert to 0-based index
        }
        
        vector<int> result = topologicalSort(N, difficulty, adjList);
        
        if (result.empty()) {
            cout << "drop" << endl;
        } else {
            for (int i = 0; i < result.size(); ++i) {
                if (i > 0) {
                    cout << " ";
                }
                cout << result[i];
            }
            cout << endl;
        }
    }
    
    return 0;
}
