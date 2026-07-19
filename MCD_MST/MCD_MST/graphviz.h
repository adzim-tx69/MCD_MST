#ifndef GRAPHVIZ_H
#define GRAPHVIZ_H

#include "data.h"

class Graphviz
{
public:

    // Export graph lengkap
    static void exportGraph(Graph &graph,
                            const std::string &filename);

    // Export MST
    static void exportMST(Graph &graph,
                          const std::string &filename);

};

#endif