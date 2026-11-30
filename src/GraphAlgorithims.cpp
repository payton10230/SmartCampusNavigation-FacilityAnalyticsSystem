/*
 * GraphAlgorithms.cpp
 * Purpose: BFS-based algorithms over a CampusGraph.
 * Author: Austin Feste
 */
#include "GraphAlgorithms.h"

#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// Runs BFS from start. Fills dist (-1 = unreachable), parent (-1 = none),
// and order (buildings in visit order). Marks visited at enqueue time.
static void runBfs(const CampusGraph& g, int start, vector<int>& dist, vector<int>& parent, vector<int>& order) 
{
    int n = g.getBuildingCount();
    dist.assign(n, -1);
    parent.assign(n, -1);
    order.clear();

    queue<int> q;
    dist[start] = 0;          // dist != -1 is also a visited flag
    q.push(start);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        order.push_back(cur);

        const vector<int>& nbrs = g.getNeighbors(cur);   // insertion order, not sorted
        for (size_t i = 0; i < nbrs.size(); i++) {
            int nb = nbrs[i];
            if (dist[nb] == -1) {
                dist[nb] = dist[cur] + 1;
                parent[nb] = cur;
                q.push(nb);
            }
        }
    }
}

// BFS reachability from a start building.
void bfsReachable(const CampusGraph& g, const string& startName) {
    int start = g.findBuilding(startName);
    if (start == -1) {
        cout << "Error: unknown building '" << startName << "'." << endl;
        return;
    }

    vector<int> dist, parent, order;
    runBfs(g, start, dist, parent, order);

    for (size_t i = 0; i < order.size(); i++) {
        cout << g.getBuildingName(order[i]) << " (distance " << dist[order[i]] << ")" << endl;
    }
    cout << "Reachable: " << order.size() << " of " << g.getBuildingCount()
         << " buildings" << endl;
}

// Fewest-connections path using BFS parent tracking.
void shortestPath(const CampusGraph& g, const string& startName, const string& destName) {
    int start = g.findBuilding(startName);
    int dest = g.findBuilding(destName);

    if (start == -1) {
        cout << "Error: unknown start building '" << startName << "'." << endl;
        return;
    }
    if (dest == -1) {
        cout << "Error: unknown destination building '" << destName << "'." << endl;
        return;
    }

    vector<int> dist, parent, order;
    runBfs(g, start, dist, parent, order);

    if (dist[dest] == -1) {
        cout << "No path exists between " << g.getBuildingName(start)
             << " and " << g.getBuildingName(dest) << "." << endl;
        return;
    }

    // Walk parents back from dest, then reverse to get start -> dest.
    vector<int> path;
    for (int cur = dest; cur != -1; cur = parent[cur]) path.push_back(cur);

    for (int i = (int)path.size() - 1; i >= 0; i--) {
        cout << g.getBuildingName(path[i]) << endl;
    }
    cout << "Number of connections: " << dist[dest] << endl;
}

// Connectivity report: totals, highest degree ties, isolated, components.
void connectivityReport(const CampusGraph& g) {
    int n = g.getBuildingCount();
    if (n == 0) {
        cout << "No buildings are loaded." << endl;
        cout << "Total buildings: 0" << endl;
        cout << "Total connections: 0" << endl;
        return;
    }

    cout << "Total buildings: " << n << endl;
    cout << "Total connections: " << g.getConnectionCount() << endl;

    // Highest degree, listing every building tied for it.
    int maxDeg = 0;
    for (int i = 0; i < n; i++) {
        if (g.getDegree(i) > maxDeg) maxDeg = g.getDegree(i);
    }
    cout << "Highest degree (" << maxDeg << "): ";
    bool first = true;
    for (int i = 0; i < n; i++) {
        if (g.getDegree(i) == maxDeg) {
            if (!first) cout << ", ";
            cout << g.getBuildingName(i);
            first = false;
        }
    }
    cout << endl;

    // Isolated buildings (degree 0).
    cout << "Isolated buildings: ";
    first = true;
    for (int i = 0; i < n; i++) {
        if (g.getDegree(i) == 0) {
            if (!first) cout << ", ";
            cout << g.getBuildingName(i);
            first = false;
        }
    }
    if (first) cout << "None";
    cout << endl;

    // Components: start a BFS from every building not yet seen.
    vector<bool> seen(n, false);
    int components = 0;
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        components++;
        vector<int> dist, parent, order;
        runBfs(g, i, dist, parent, order);
        for (size_t k = 0; k < order.size(); k++) seen[order[k]] = true;
    }
    cout << "Connected components: " << components << endl;
}
