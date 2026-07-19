        #include "dijkstra.h"

        #include <iostream>
        #include <vector>
        #include <queue>
        #include <algorithm>
        #include <iomanip>

        using namespace std;

        // ======================================
        // Algoritma Dijkstra
        // ======================================
        void Dijkstra::shortestPath(Graph &graph,
                                    int start,
                                    int tujuan)
        {
            int n = graph.size();

            if(start < 0 || start >= n ||
            tujuan < 0 || tujuan >= n)
            {
                cout << "Titik tidak valid!" << endl;
                return;
            }

            vector<double> distance(n, 1e9);
            vector<int> parent(n, -1);

            priority_queue<
                pair<double,int>,
                vector<pair<double,int>>,
                greater<pair<double,int>>
            > pq;

            distance[start] = 0;
            pq.push({0,start});

            while(!pq.empty())
            {
                int current = pq.top().second;
                double cost = pq.top().first;

                pq.pop();

                if(cost > distance[current])
                    continue;

                for(const Edge &edge : graph.adjList[current])
                {
                    double newDistance = distance[current] + edge.bobot;

                    if(newDistance < distance[edge.tujuan])
                    {
                        distance[edge.tujuan] = newDistance;

                        parent[edge.tujuan] = current;

                        pq.push(
                        {
                            newDistance,
                            edge.tujuan
                        });
                    }
                }
            }

            cout << "\n=========================================\n";
            cout << "      HASIL ALGORITMA DIJKSTRA\n";
            cout << "=========================================\n\n";

            cout << "Titik Awal : "
                << graph.getKode(start)
                << " - "
                << graph.getNama(start)
                << endl;

            cout << "Tujuan     : "
                << graph.getKode(tujuan)
                << " - "
                << graph.getNama(tujuan)
                << endl;

            if(distance[tujuan] == 1e9)
            {
                cout << "\nTidak ditemukan jalur.\n";
                return;
            }

            vector<int> path;

            for(int v = tujuan; v != -1; v = parent[v])
                path.push_back(v);

            reverse(path.begin(), path.end());

            cout << "\nJalur Terpendek\n\n";

            for(size_t i=0;i<path.size();i++)
            {
                cout << graph.getKode(path[i]);

                if(i != path.size()-1)
                    cout << " -> ";
            }

            cout << "\n\n";

            cout << "Detail Jalur\n\n";

            for(size_t i=0;i<path.size();i++)
            {
                cout << graph.getKode(path[i])
                    << " - "
                    << graph.getNama(path[i])
                    << endl;
            }

            cout << fixed << setprecision(1);

            cout << "\nTotal Jarak : "
                << distance[tujuan]
                << " km";

            cout << "\n\n=========================================\n";
        }
        // ======================================
    // Mengembalikan Jalur Dijkstra
    // ======================================
    vector<int> Dijkstra::getPath(Graph &graph,
                                int start,
                                int tujuan)
    {
        int n = graph.size();

        vector<double> distance(n, 1e9);
        vector<int> parent(n, -1);

        priority_queue<
            pair<double,int>,
            vector<pair<double,int>>,
            greater<pair<double,int>>
        > pq;

        distance[start] = 0;
        pq.push({0,start});

        while(!pq.empty())
        {
            int current = pq.top().second;
            double cost = pq.top().first;
            pq.pop();

            if(cost > distance[current])
                continue;

            for(const Edge &edge : graph.adjList[current])
            {
                double newDistance = distance[current] + edge.bobot;

                if(newDistance < distance[edge.tujuan])
                {
                    distance[edge.tujuan] = newDistance;
                    parent[edge.tujuan] = current;

                    pq.push(
                    {
                        newDistance,
                        edge.tujuan
                    });
                }
            }
        }

        vector<int> path;

        if(distance[tujuan] == 1e9)
            return path;

        for(int v = tujuan; v != -1; v = parent[v])
        {
            path.push_back(v);
        }

        reverse(path.begin(), path.end());

        return path;
    }   