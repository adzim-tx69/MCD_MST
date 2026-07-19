#include "kruskal.h"

#include <iostream>
#include <algorithm>
#include <iomanip>
#include <vector>
#include <utility>

using namespace std;

// ======================================
// FIND
// ======================================
int Kruskal::find(vector<int>& parent,
                  int i)
{
    if(parent[i] != i)
        parent[i] = find(parent,parent[i]);

    return parent[i];
}

// ======================================
// UNION
// ======================================
void Kruskal::unionSet(vector<int>& parent,
                       vector<int>& rank,
                       int x,
                       int y)
{
    int rootX = find(parent,x);
    int rootY = find(parent,y);

    if(rootX == rootY)
        return;

    if(rank[rootX] < rank[rootY])
    {
        parent[rootX] = rootY;
    }
    else if(rank[rootX] > rank[rootY])
    {
        parent[rootY] = rootX;
    }
    else
    {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

// ======================================
// MENDAPATKAN MST
// ======================================
vector<MSTEdge> Kruskal::getMST(Graph &graph)
{
    vector<MSTEdge> semuaEdge;

    int n = graph.size();

    // Mengambil seluruh edge
    for(int i = 0; i < n; i++)
    {
        for(const Edge &edge : graph.adjList[i])
        {
            if(i < edge.tujuan)
            {
                semuaEdge.push_back(
                {
                    i,
                    edge.tujuan,
                    edge.bobot
                });
            }
        }
    }

    // Urutkan berdasarkan bobot
    sort(semuaEdge.begin(),
         semuaEdge.end(),
         [](MSTEdge a, MSTEdge b)
         {
             return a.bobot < b.bobot;
         });

    vector<int> parent(n);
    vector<int> rank(n,0);

    for(int i = 0; i < n; i++)
        parent[i] = i;

    vector<MSTEdge> hasil;

    for(const MSTEdge &e : semuaEdge)
    {
        int x = find(parent,e.asal);
        int y = find(parent,e.tujuan);

        if(x != y)
        {
            hasil.push_back(e);
            unionSet(parent,rank,x,y);
        }
    }

    return hasil;
}

// ======================================
// MENGAMBIL EDGE MST UNTUK HTML
// ======================================
vector<pair<int,int>> Kruskal::getMSTEdges(Graph &graph)
{
    vector<pair<int,int>> hasil;

    vector<MSTEdge> mst = getMST(graph);

    for(const MSTEdge &e : mst)
    {
        hasil.push_back(
        {
            e.asal,
            e.tujuan
        });
    }

    return hasil;
}

// ======================================
// MENAMPILKAN MST
// ======================================
void Kruskal::minimumSpanningTree(Graph &graph)
{
    vector<MSTEdge> mst = getMST(graph);

    double total = 0;

    cout << "\n=========================================\n";
    cout << "     HASIL KRUSKAL (MST)\n";
    cout << "=========================================\n\n";

    cout << "Edge yang dipilih:\n\n";

    for(const MSTEdge &e : mst)
    {
        cout
            << graph.getKode(e.asal)
            << " - "
            << graph.getKode(e.tujuan)
            << " ("
            << fixed
            << setprecision(1)
            << e.bobot
            << " km)"
            << endl;

        total += e.bobot;
    }

    cout << "\n-----------------------------------------\n";

    cout << "Total Bobot MST : "
         << fixed
         << setprecision(1)
         << total
         << " km\n";

    cout << "=========================================\n";
}