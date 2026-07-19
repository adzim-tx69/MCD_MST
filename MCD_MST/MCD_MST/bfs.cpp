#include "bfs.h"

#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// ======================================
// Breadth First Search
// ======================================
void BFS::traversal(Graph &graph, int start)
{
    int n = graph.size();

    if(start < 0 || start >= n)
    {
        cout << "Titik awal tidak valid!" << endl;
        return;
    }

    vector<bool> visited(n, false);
    vector<int> hasil;
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while(!q.empty())
    {
        int current = q.front();
        q.pop();

        hasil.push_back(current);

        for(const Edge &edge : graph.adjList[current])
        {
            if(!visited[edge.tujuan])
            {
                visited[edge.tujuan] = true;
                q.push(edge.tujuan);
            }
        }
    }

    cout << "\n=========================================\n";
    cout << "         HASIL BFS TRAVERSAL\n";
    cout << "=========================================\n\n";

    cout << "Titik Awal : "
         << graph.getKode(start)
         << " - "
         << graph.getNama(start)
         << "\n\n";

    cout << "Urutan BFS :\n\n";

    for(size_t i = 0; i < hasil.size(); i++)
    {
        cout << graph.getKode(hasil[i]);

        if(i != hasil.size()-1)
            cout << " -> ";
    }

    cout << "\n\n-----------------------------------------\n\n";

    cout << "Detail Kunjungan :\n\n";

    for(int node : hasil)
    {
        cout << graph.getKode(node)
             << " - "
             << graph.getNama(node)
             << endl;
    }

    cout << "\n=========================================\n";
}