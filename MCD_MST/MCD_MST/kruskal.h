#ifndef KRUSKAL_H
#define KRUSKAL_H

#include "data.h"
#include <vector>
#include <utility>

using namespace std;

// =========================
// Struktur Edge MST
// =========================
struct MSTEdge
{
    int asal;
    int tujuan;
    double bobot;
};

// =========================
// Class Kruskal
// =========================
class Kruskal
{
private:

    static int find(vector<int>& parent,
                    int i);

    static void unionSet(vector<int>& parent,
                         vector<int>& rank,
                         int x,
                         int y);

public:

    // Mengembalikan hasil MST
    static vector<MSTEdge> getMST(Graph &graph);

    // TAMBAHKAN INI
    static vector<pair<int,int>> getMSTEdges(Graph &graph);

    // Menampilkan MST
    static void minimumSpanningTree(Graph &graph);

};

#endif