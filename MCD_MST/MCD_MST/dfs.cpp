#include "dfs.h"

#include <iostream>
#include <vector>

using namespace std;

// ======================================
// DFS Rekursif
// ======================================
void DFS::dfsRecursive(Graph &graph,
                       int vertex,
                       vector<bool> &visited,
                       vector<int> &hasil)
{
    visited[vertex] = true;

    hasil.push_back(vertex);

    for(const Edge &edge : graph.adjList[vertex])
    {
        if(!visited[edge.tujuan])
        {
            dfsRecursive(graph,
                         edge.tujuan,
                         visited,
                         hasil);
        }
    }
}

// ======================================
// Menjalankan DFS
// ======================================
void DFS::traversal(Graph &graph,
                    int start)
{
    int n = graph.size();

    if(start < 0 || start >= n)
    {
        cout << "Titik awal tidak valid!\n";
        return;
    }

    vector<bool> visited(n,false);

    vector<int> hasil;

    cout << "\n=========================================\n";
    cout << "         HASIL DFS TRAVERSAL\n";
    cout << "=========================================\n\n";

    cout << "Titik Awal : "
         << graph.getKode(start)
         << " - "
         << graph.getNama(start)
         << "\n\n";

    dfsRecursive(graph,
                 start,
                 visited,
                 hasil);

    cout << "Urutan DFS :\n\n";

    for(size_t i=0;i<hasil.size();i++)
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