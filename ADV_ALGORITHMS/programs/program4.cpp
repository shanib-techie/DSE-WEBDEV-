#include <iostream>
using namespace std;

#define INF 99999

struct Edge
{
    int source, destination, weight;
};

int main()
{
    int vertices, edges;
    int source;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    cout << "Enter number of edges: ";
    cin >> edges;

    Edge edge[100];

    cout << "Enter source, destination and weight of edges:\n";

    for (int i = 0; i < edges; i++)
    {
        cin >> edge[i].source
            >> edge[i].destination
            >> edge[i].weight;
    }

    cout << "Enter source vertex: ";
    cin >> source;

    int distance[100];

    // Initialize distances
    for (int i = 0; i < vertices; i++)
    {
        distance[i] = INF;
    }

    distance[source] = 0;

    // Relax all edges V-1 times
    for (int i = 1; i < vertices; i++)
    {
        for (int j = 0; j < edges; j++)
        {
            int u = edge[j].source;
            int v = edge[j].destination;
            int w = edge[j].weight;

            if (distance[u] != INF &&
                distance[u] + w < distance[v])
            {
                distance[v] = distance[u] + w;
            }
        }
    }

    // Check for negative weight cycle
    for (int i = 0; i < edges; i++)
    {
        int u = edge[i].source;
        int v = edge[i].destination;
        int w = edge[i].weight;

        if (distance[u] != INF &&
            distance[u] + w < distance[v])
        {
            cout << "\nGraph contains a negative weight cycle.";
            return 0;
        }
    }

    // Display shortest distances
    cout << "\nShortest distances from source vertex "
         << source << ":\n";

    cout << "Vertex\tDistance\n";

    for (int i = 0; i < vertices; i++)
    {
        if (distance[i] == INF)
            cout << i << "\t" << "INF" << endl;
        else
            cout << i << "\t" << distance[i] << endl;
    }

    return 0;
}