#include "data.h"

#include <iomanip>

using namespace std;


// =========================
// Constructor
// =========================
Graph::Graph()
{

    tambahVertex('A',"McD Kota Wisata Cibubur");
    tambahVertex('B',"McD Plaza Cibubur");
    tambahVertex('C',"McD Gas Station Cibubur");
    tambahVertex('D',"McD Cipayung");
    tambahVertex('E',"McD Lenteng Agung");
    tambahVertex('F',"McD Kelapa Dua");
    tambahVertex('G',"McD Margonda");
    tambahVertex('H',"McD Kartini Depok");
    tambahVertex('I',"McD DTC");
    tambahVertex('J',"McD Cinere");
    tambahVertex('K',"McD Bojongsari");

    adjList.resize(vertex.size());

    // Edge sesuai data
    tambahEdge(0,1,9.5);
    tambahEdge(0,2,13.0);

    tambahEdge(1,2,3.7);

    tambahEdge(2,3,6.9);

    tambahEdge(3,4,11.0);
    tambahEdge(3,5,7.8);

    tambahEdge(4,5,4.1);
    tambahEdge(4,6,7.4);

    tambahEdge(5,6,5.9);

    tambahEdge(6,7,4.2);
    tambahEdge(6,8,6.3);
    tambahEdge(6,9,14.0);

    tambahEdge(7,8,5.1);

    tambahEdge(8,9,10.0);
    tambahEdge(8,10,8.1);

    tambahEdge(9,10,13.0);

    tambahEdge(6,2,9.4);    // G - C
    tambahEdge(7,2,8.7);    // H - C
    tambahEdge(7,1,12.4);   // H - B
    tambahEdge(3,0,11.2);   // D - A
    tambahEdge(9,3,27.7);   // J -> D

    tambahEdge(9,4,17.5);   // J - E
    tambahEdge(10,7,12.8);  // K - H
}
    

// =========================
// Tambah Vertex
// =========================
void Graph::tambahVertex(char kode, string nama)
{
    vertex.push_back(Vertex(kode,nama));
}

// =========================
// Tambah Edge
// =========================
void Graph::tambahEdge(int asal,
                       int tujuan,
                       double bobot)
{

    adjList[asal].push_back(
        Edge(tujuan,bobot)
    );

    adjList[tujuan].push_back(
        Edge(asal,bobot)
    );

}

// =========================
// Jumlah Vertex
// =========================
int Graph::size()
{
    return vertex.size();
}

// =========================
// Nama Vertex
// =========================
string Graph::getNama(int index)
{
    return vertex[index].nama;
}

// =========================
// Kode Vertex
// =========================
char Graph::getKode(int index)
{
    return vertex[index].kode;
}

// =========================
// Cari Index
// =========================
int Graph::getIndex(char kode)
{
    kode = toupper(kode);

    for(int i=0;i<vertex.size();i++)
    {
        if(vertex[i].kode==kode)
            return i;
    }

    return -1;
}

// =========================
// Tampilkan Graph
// =========================
void Graph::tampilkanGraph()
{

    cout<<"\n=========== GRAPH ===========\n\n";

    for(int i=0;i<vertex.size();i++)
    {

        cout<<vertex[i].kode
            <<" - "
            <<vertex[i].nama
            <<endl;

        for(auto edge : adjList[i])
        {
            cout<<"   -> "
                <<vertex[edge.tujuan].kode
                <<" ("
                <<fixed
                <<setprecision(1)
                <<edge.bobot
                <<" km)"
                <<endl;
        }

        cout<<endl;
    }

}