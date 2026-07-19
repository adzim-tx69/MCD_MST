#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "data.h"
#include <vector>

using namespace std;

class Dijkstra
{
public:

    // Menampilkan hasil ke terminal
    static void shortestPath(Graph &graph,
                             int start,
                             int tujuan);

    // Mengembalikan jalur Dijkstra
    static vector<int> getPath(Graph &graph,
                               int start,
                               int tujuan);

};

#endif