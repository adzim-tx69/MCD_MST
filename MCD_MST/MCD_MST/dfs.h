#ifndef DFS_H
#define DFS_H

#include "data.h"
#include <vector>

class DFS
{
private:

    // Fungsi rekursif DFS
    static void dfsRecursive(Graph &graph,
                             int vertex,
                             std::vector<bool> &visited,
                             std::vector<int> &hasil);

public:

    // Menjalankan DFS
    static void traversal(Graph &graph,
                          int start);

};

#endif