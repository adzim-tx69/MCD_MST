#include <iostream>
#include <iomanip>
#include <cctype>
#include <vector>
#include <utility>

#include "data.h"
#include "bfs.h"
#include "dfs.h"
#include "dijkstra.h"
#include "kruskal.h"
#include "graphviz.h"
#include "html.h"

using namespace std;

//==========================================
// Menu
//==========================================
void tampilkanMenu()
{
    cout << "\n";
    cout << "=============================================\n";
    cout << "   SISTEM PENENTUAN RUTE McDONALD'S DEPOK\n";
    cout << "=============================================\n";
    cout << "1. Tampilkan Graph\n";
    cout << "2. Breadth First Search (BFS)\n";
    cout << "3. Depth First Search (DFS)\n";
    cout << "4. Dijkstra (Rute Terpendek)\n";
    cout << "5. Kruskal (Minimum Spanning Tree)\n";
    cout << "6. Export Graphviz (.dot)\n";
    cout << "7. Generate Map HTML\n";   // Tambahkan ini
    cout << "0. Keluar\n";
    cout << "=============================================\n";
    cout << "Pilih Menu : ";
}

int main()
{
    Graph graph;

    int pilihan;

    do
    {
        tampilkanMenu();
        cin >> pilihan;

        switch(pilihan)
        {

        case 1:
        {
            graph.tampilkanGraph();
            break;
        }

        case 2:
        {
            char awal;

            cout << "Masukkan Titik Awal (A-K): ";
            cin >> awal;

            BFS::traversal(graph,
                           graph.getIndex(toupper(awal)));

            break;
        }

        case 3:
        {
            char awal;

            cout << "Masukkan Titik Awal (A-K): ";
            cin >> awal;

            DFS::traversal(graph,
                           graph.getIndex(toupper(awal)));

            break;
        }

        case 4:
        {
            char awal, tujuan;

            cout << "Masukkan Titik Awal (A-K): ";
            cin >> awal;

            cout << "Masukkan Titik Tujuan (A-K): ";
            cin >> tujuan;

            Dijkstra::shortestPath(
                graph,
                graph.getIndex(toupper(awal)),
                graph.getIndex(toupper(tujuan))
            );

            break;
        }

        case 5:
        {
            Kruskal::minimumSpanningTree(graph);
            break;
        }

  case 6:
{
    Graphviz::exportGraph(graph, "graph.dot");
    Graphviz::exportMST(graph, "mst.dot");

    cout << "\nFile graph.dot berhasil dibuat.";
    cout << "\nFile mst.dot berhasil dibuat.\n";

    break;
}

case 7:
{
    char awal, tujuan;

    cout << "Masukkan Titik Awal (A-K): ";
    cin >> awal;

    cout << "Masukkan Titik Tujuan (A-K): ";
    cin >> tujuan;

    vector<int> dijkstraPath =
        Dijkstra::getPath(
            graph,
            graph.getIndex(toupper(awal)),
            graph.getIndex(toupper(tujuan))
        );

    vector<pair<int,int>> mstEdges =
        Kruskal::getMSTEdges(graph);

    Html::generate(
        graph,
        dijkstraPath,
        mstEdges,
        "mcd_map.html"
    );

    cout << "\nFile mcd_map.html berhasil dibuat.\n";

    break;
}

        case 0:
        {
            cout << "\nTerima kasih telah menggunakan program.\n";
            break;
        }

        default:
        {
            cout << "\nPilihan tidak tersedia!\n";
            break;
        }

        }

    } while(pilihan != 0);

    return 0;
}