#ifndef HTML_H
#define HTML_H

#include "data.h"
#include <string>
#include <vector>

using namespace std;

class Html
{
public:

    // Membuat file mcd_map.html
    static void generate(
        Graph &graph,
        const vector<int> &dijkstraPath,
        const vector<pair<int,int>> &mstEdges,
        const string &fileName = "mcd_map.html"
    );

};

#endif