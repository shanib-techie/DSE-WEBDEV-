#include <iostream>
#include <algorithm>
using namespace std;

int parent[100];

int findParent(int node)
{
    if (parent[node] == node)
        return node;

    return parent[node] = findParent(parent[node]);
}

void unionSet(int u, int v)
{
    int p1 = findParent(u);
    int p2 = findParent(v);

    parent[p1] = p2;
}

int main()
{
    int n, e;
    int u, v, w;
    int totalCost = 0;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    int edges[100][3];

    cout << "Enter edges (source destination weight):\n";

    for (int i = 0; i < e; i++)
    {
        cin >> edges[i][0] >> edges[i][1] >> edges[i][2];
    }

    // Sort edges according to weight
    for (int i = 0; i < e - 1; i++)
    {
        for (int j = 0; j < e - i - 1; j++)
        {
            if (edges[j][2] > edges[j + 1][2])
            {
                swap(edges[j][0], edges[j + 1][0]);
                swap(edges[j][1], edges[j + 1][1]);
                swap(edges[j][2], edges[j + 1][2]);
            }
        }
    }

    // Initially, every vertex is its own parent
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    cout << "\nEdges in Minimum Spanning Tree:\n";

    int count = 0;

    for (int i = 0; i < e; i++)
    {
        u = edges[i][0];
        v = edges[i][1];
        w = edges[i][2];

        // Check whether adding edge creates a cycle
        if (findParent(u) != findParent(v))
        {
            cout << u << " - " << v << " : " << w << endl;

            totalCost += w;
            unionSet(u, v);

            count++;

            if (count == n - 1)
                break;
        }
    }

    if (count == n - 1)
        cout << "\nMinimum Cost of MST = " << totalCost;
    else
        cout << "\nMST is not possible because graph is disconnected.";

    return 0;
}