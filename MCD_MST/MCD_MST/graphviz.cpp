#include "graphviz.h"
#include "kruskal.h"

#include <fstream>
#include <iomanip>

using namespace std;

// ======================================
// Export Graph Lengkap
// ======================================
void Graphviz::exportGraph(Graph &graph,
                           const string &filename)
{
    ofstream file(filename);

    if(!file.is_open())
    {
        cout << "Gagal membuat file "
             << filename
             << endl;
        return;
    }

    file << "graph McD_Depok\n";
    file << "{\n";

    file << "    overlap=false;\n";
    file << "    splines=true;\n";
    file << "    layout=neato;\n\n";

    file << "    node [shape=circle, style=filled, fillcolor=gold];\n\n";

    // Vertex
    for(int i=0;i<graph.size();i++)
    {
        file
        << "    "
        << graph.getKode(i)
        << " [label=\""
        << graph.getKode(i)
        << "\"];\n";
    }

    file << "\n";

    // Edge
    for(int i=0;i<graph.size();i++)
    {
        for(const Edge &edge : graph.adjList[i])
        {
            if(i < edge.tujuan)
            {
                file
                << "    "
                << graph.getKode(i)
                << " -- "
                << graph.getKode(edge.tujuan)
                << " [label=\""
                << fixed
                << setprecision(1)
                << edge.bobot
                << " km\"];\n";
            }
        }
    }

    file << "}\n";

    file.close();

    cout << "graph.dot berhasil dibuat.\n";
}

// ======================================
// Export MST
// ======================================
void Graphviz::exportMST(Graph &graph,
                         const string &filename)
{
    vector<MSTEdge> mst =
        Kruskal::getMST(graph);

    ofstream file(filename);

    if(!file.is_open())
    {
        cout << "Gagal membuat file "
             << filename
             << endl;
        return;
    }

    file << "graph MST\n";
    file << "{\n";

    file << "    overlap=false;\n";
    file << "    splines=true;\n";
    file << "    layout=neato;\n\n";

    file << "    node [shape=circle, style=filled, fillcolor=lightgreen];\n";

    file << "    edge [color=red, penwidth=2];\n\n";

    // Vertex
    for(int i=0;i<graph.size();i++)
    {
        file
        << "    "
        << graph.getKode(i)
        << " [label=\""
        << graph.getKode(i)
        << "\"];\n";
    }

    file << "\n";

    // Edge MST
    for(const MSTEdge &e : mst)
    {
        file
        << "    "
        << graph.getKode(e.asal)
        << " -- "
        << graph.getKode(e.tujuan)
        << " [label=\""
        << fixed
        << setprecision(1)
        << e.bobot
        << " km\"];\n";
    }

    file << "}\n";

    file.close();

    cout << "mst.dot berhasil dibuat.\n";
}