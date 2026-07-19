#ifndef DATA_H
#define DATA_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// =========================
// Struktur Edge
// =========================
struct Edge
{
    int tujuan;
    double bobot;

    Edge(int t, double b)
    {
        tujuan = t;
        bobot = b;
    }
};

// =========================
// Struktur Vertex
// =========================
struct Vertex
{
    char kode;
    string nama;

    Vertex(char k, string n)
    {
        kode = k;
        nama = n;
    }
};

// =========================
// Class Graph
// =========================
class Graph
{

private:

    vector<Vertex> vertex;

public:

    vector<vector<Edge>> adjList;

    Graph();

    void tambahVertex(char kode, string nama);

    void tambahEdge(int asal,
                    int tujuan,
                    double bobot);

    int size();

    string getNama(int index);

    char getKode(int index);

    int getIndex(char kode);

    void tampilkanGraph();

};

#endif