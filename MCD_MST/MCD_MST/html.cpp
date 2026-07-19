#include "html.h"

#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>

using namespace std;

void Html::generate(Graph &graph,
                    const vector<int> &dijkstraPath,
                    const vector<pair<int,int>> &mstEdges,
                    const string &fileName)
{
    ofstream html(fileName);

    if(!html.is_open())
    {
        cout << "Gagal membuat file HTML!\n";
        return;
    }

    //========================================
    // Membaca koordinat.txt
    //========================================

    vector<pair<double,double>> koordinat;

    ifstream fileKoordinat("koordinat.txt");

    double lat, lon;

    while(fileKoordinat >> lat >> lon)
    {
        koordinat.push_back({lat,lon});
    }

    fileKoordinat.close();

    if(koordinat.size()!=graph.size())
    {
        cout<<"Jumlah koordinat tidak sesuai dengan jumlah vertex!\n";
        html.close();
        return;
    }

    //========================================
    // HEADER HTML
    //========================================

    html << "<!DOCTYPE html>\n";
    html << "<html>\n";
    html << "<head>\n";

    html << "<meta charset=\"UTF-8\">\n";

    html << "<title>McDonald's Depok Graph</title>\n";

    html << "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";

    html << "<link rel=\"stylesheet\" href=\"https://unpkg.com/leaflet/dist/leaflet.css\"/>\n";

    //========================================
    // CSS
    //========================================

    html << "<style>\n";

    html << "body{margin:0;font-family:Arial;background:#f4f4f4;}\n";

    html << "#map{height:100vh;width:100%;}\n";

    html << ".panel{\n";
    html << "position:absolute;\n";
    html << "z-index:999;\n";
    html << "top:10px;\n";
    html << "left:10px;\n";
    html << "width:340px;\n";
    html << "background:white;\n";
    html << "padding:15px;\n";
    html << "border-radius:12px;\n";
    html << "box-shadow:0 0 15px rgba(0,0,0,.3);\n";
    html << "max-height:92vh;\n";
    html << "overflow:auto;\n";
    html << "}\n";

    html << ".judul{\n";
    html << "font-size:20px;\n";
    html << "font-weight:bold;\n";
    html << "text-align:center;\n";
    html << "margin-bottom:10px;\n";
    html << "}\n";

    html << ".legend div{\n";
    html << "margin:4px 0;\n";
    html << "}\n";

    html << "table{\n";
    html << "border-collapse:collapse;\n";
    html << "width:100%;\n";
    html << "font-size:11px;\n";
    html << "}\n";

    html << "th,td{\n";
    html << "border:1px solid #ccc;\n";
    html << "padding:4px;\n";
    html << "text-align:center;\n";
    html << "}\n";

    html << "button{\n";
    html << "width:100%;\n";
    html << "margin-top:5px;\n";
    html << "padding:8px;\n";
    html << "border:none;\n";
    html << "background:#1976d2;\n";
    html << "color:white;\n";
    html << "border-radius:6px;\n";
    html << "cursor:pointer;\n";
    html << "font-weight:bold;\n";
    html << "}\n";

    html << "button:hover{\n";
    html << "background:#0d47a1;\n";
    html << "}\n";

    html << ".edgeLabel{\n";
html << "background:transparent;\n";
html << "border:none;\n";
html << "font-size:11px;\n";
html << "font-weight:bold;\n";
html << "}\n";

    html << "</style>\n";

    html << "</head>\n";

    //========================================
    // BODY
    //========================================

    html << "<body>\n";

    html << "<div class='panel'>\n";

    html << "<div class='judul'>McDonald's Depok</div>\n";

    html << "<b>Visualisasi Algoritma Graph</b><br><br>\n";

    html << "<div class='legend'>\n";
    html << "<div>🔵 Graph</div>\n";
    html << "<div>🔴 Dijkstra</div>\n";
    html << "<div>🟢 Minimum Spanning Tree</div>\n";
    html << "<div>🚗 Animasi Kendaraan</div>\n";
    html << "</div><br>\n";

    html << "<button onclick='showGraph()'>Graph</button>\n";
    html << "<button onclick='showDijkstra()'>Dijkstra</button>\n";
    html << "<button onclick='showMST()'>MST</button>\n";
    html << "<button onclick='playCar()'>Play Mobil</button>\n";
    html << "<button onclick='resetMap()'>Reset</button>\n";

    html << "<br><br>";

    html << "<div id='info'></div>";

    html << "<br>";

    html << "<div id='table'></div>";

    html << "</div>\n";

    html << "<div id='map'></div>\n";

    html << "<script src='https://unpkg.com/leaflet/dist/leaflet.js'></script>\n";

    html << "<script>\n";

        //========================================
    // DATA KOORDINAT
    //========================================

    html << "let points = [\n";

    for(int i=0; i<koordinat.size(); i++)
    {
        html << "["

             << koordinat[i].first

             << ","

             << koordinat[i].second

             << "]";

        if(i != koordinat.size()-1)
            html << ",";

        html << "\n";
    }

    html << "];\n\n";


    //========================================
    // NAMA LOKASI
    //========================================

    html << "let names = [\n";

    for(int i=0; i<graph.size(); i++)
    {
        html << "\""

             << graph.getNama(i)

             << "\"";

        if(i != graph.size()-1)
            html << ",";

        html << "\n";
    }

    html << "];\n\n";


    //========================================
    // KODE LOKASI
    //========================================

    html << "let codes = [\n";

    for(int i=0; i<graph.size(); i++)
    {
        html << "\""

             << graph.getKode(i)

             << "\"";

        if(i != graph.size()-1)
            html << ",";

        html << "\n";
    }

    html << "];\n\n";


    //========================================
    // MEMBUAT MAP
    //========================================

    html << "let map = L.map('map').setView(points[0],12);\n";

    html << "L.tileLayer("
            "'https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png',"
            "{attribution:'&copy; OpenStreetMap'}"
            ").addTo(map);\n\n";


    //========================================
    // ICON
    //========================================

    html << "let startIcon=L.icon({"

            "iconUrl:'https://raw.githubusercontent.com/pointhi/leaflet-color-markers/master/img/marker-icon-green.png',"

            "shadowUrl:'https://unpkg.com/leaflet@1.9.4/dist/images/marker-shadow.png',"

            "iconSize:[25,41],"

            "iconAnchor:[12,41]"

            "});\n";


    html << "let normalIcon=L.icon({"

            "iconUrl:'https://raw.githubusercontent.com/pointhi/leaflet-color-markers/master/img/marker-icon-blue.png',"

            "shadowUrl:'https://unpkg.com/leaflet@1.9.4/dist/images/marker-shadow.png',"

            "iconSize:[25,41],"

            "iconAnchor:[12,41]"

            "});\n\n";


    //========================================
    // MARKER
    //========================================

    html << "let markers=[];\n";

    html << "for(let i=0;i<points.length;i++){\n";

    html << "let icon=(i==0)?startIcon:normalIcon;\n";

    html << "let m=L.marker(points[i],{icon:icon}).addTo(map);\n";

    html << "m.bindPopup("
            "'<b>'+codes[i]+'</b><br>'+"
            "names[i]+"
            "'<br>Lat : '+points[i][0]+"
            "'<br>Lng : '+points[i][1]"
            ");\n";

    html << "markers.push(m);\n";

    html << "}\n\n";


    //========================================
    // LAYER GRAPH
    //========================================

    html << "let graphLayer=L.layerGroup().addTo(map);\n";

    html << "let dijkstraLayer=L.layerGroup().addTo(map);\n";

    html << "let mstLayer=L.layerGroup().addTo(map);\n\n";

        //========================================
    // GRAPH (EDGE SESUAI DATA.CPP)
    //========================================

    html << "let graphEdges=[];\n\n";

    for(int i=0; i<graph.size(); i++)
    {
        for(auto edge : graph.adjList[i])
        {
            // Hindari edge ganda (A-B dan B-A)
            if(i < edge.tujuan)
            {
                html << "graphEdges.push({";

                html << "from:" << i << ",";

                html << "to:" << edge.tujuan << ",";

                html << "weight:" << edge.bobot;

                html << "});\n";
            }
        }
    }

    html << "\n";

    //========================================
    // GAMBAR GRAPH
    //========================================

    html << "function showGraph(){\n";

    html << "graphLayer.clearLayers();\n";

    html << "graphEdges.forEach(function(e){\n";

    html << "let line=L.polyline(\n";

    html << "[points[e.from],points[e.to]],\n";

    html << "{color:'blue',weight:3}\n";

    html << ").addTo(graphLayer);\n";

    html << "\n";

    html << "line.bindPopup('Jarak : '+e.weight+' km');\n";

    html << "\n";

    html << "let mid=[\n";

    html << "(points[e.from][0]+points[e.to][0])/2,\n";

    html << "(points[e.from][1]+points[e.to][1])/2\n";

    html << "];\n";

    html << "\n";

    html << "L.marker(mid,{\n";

    html << "interactive:false,\n";

    html << "icon:L.divIcon({\n";

    html << "className:'edgeLabel',\n";

    html << "html:'<div style=\"background:white;padding:2px;border:1px solid gray;border-radius:4px;font-size:11px;\">'+e.weight+' km</div>'\n";

    html << "})\n";

    html << "}).addTo(graphLayer);\n";

    html << "\n";

    html << "});\n";

    html << "}\n\n";

    html << "showGraph();\n\n";

        //========================================
    // HASIL DIJKSTRA DARI C++
    //========================================

    html << "let dijkstraPath=[";
    
    for(size_t i=0;i<dijkstraPath.size();i++)
    {
        html << dijkstraPath[i];

        if(i!=dijkstraPath.size()-1)
            html << ",";
    }

    html << "];\n\n";

        html << "function showDijkstra(){\n";

    html << "dijkstraLayer.clearLayers();\n";

    html << "if(dijkstraPath.length<2)return;\n";

    html << "let total=0;\n";

    html << "for(let i=0;i<dijkstraPath.length-1;i++){\n";

    html << "let a=dijkstraPath[i];\n";

    html << "let b=dijkstraPath[i+1];\n";

    html << "let w=0;\n";

    html << "graphEdges.forEach(function(e){\n";

    html << "if((e.from==a&&e.to==b)||(e.from==b&&e.to==a))\n";

    html << "w=e.weight;\n";

    html << "});\n";

    html << "total+=w;\n";

    html << "let line=L.polyline(\n";

    html << "[points[a],points[b]],\n";

    html << "{color:'red',weight:6}\n";

    html << ").addTo(dijkstraLayer);\n";

    html << "line.bindPopup('Dijkstra : '+w+' km');\n";

    html << "}\n";

    html << "document.getElementById('info').innerHTML=";

    html << "'<b>Algoritma Dijkstra</b><br>Total Jarak : '+";

    html << "total.toFixed(1)+' km';\n";

    html << "}\n\n";

        html << "function drawStartFinish(){\n";

    html << "if(dijkstraPath.length==0)return;\n";

    html << "let s=dijkstraPath[0];\n";

    html << "let t=dijkstraPath[dijkstraPath.length-1];\n";

    html << "markers[s].openPopup();\n";

    html << "markers[t].bindPopup(markers[t].getPopup().getContent()+'<br><b>Tujuan</b>');\n";

    html << "}\n\n";

        html << "showDijkstra();\n";

            //========================================
    // HASIL KRUSKAL DARI C++
    //========================================

    html << "let mstEdges=[\n";

    for(size_t i=0;i<mstEdges.size();i++)
    {
        html << "["

             << mstEdges[i].first

             << ","

             << mstEdges[i].second

             << "]";

        if(i!=mstEdges.size()-1)
            html << ",";

        html << "\n";
    }

    html << "];\n\n";

        //========================================
    // TAMPILKAN MST
    //========================================

    html << "function showMST(){\n";

    html << "mstLayer.clearLayers();\n";

    html << "let total=0;\n";

    html << "\n";

    html << "mstEdges.forEach(function(e){\n";

    html << "let a=e[0];\n";

    html << "let b=e[1];\n";

    html << "let w=0;\n";

    html << "\n";

    html << "graphEdges.forEach(function(g){\n";

    html << "if((g.from==a&&g.to==b)||(g.from==b&&g.to==a))\n";

    html << "w=g.weight;\n";

    html << "});\n";

    html << "\n";

    html << "total+=w;\n";

    html << "\n";

    html << "let line=L.polyline(\n";

    html << "[points[a],points[b]],\n";

    html << "{\n";

    html << "color:'green',\n";

    html << "weight:5,\n";

    html << "dashArray:'10,8'\n";

    html << "}\n";

    html << ").addTo(mstLayer);\n";

    html << "\n";

    html << "line.bindPopup('MST : '+w+' km');\n";

    html << "\n";

    html << "});\n";

    html << "\n";

    html << "document.getElementById('info').innerHTML+=";

    html << "'<br><b>Total MST : </b>'+";

    html << "total.toFixed(1)+' km';\n";

    html << "\n";

    html << "}\n\n";

        html << "showMST();\n";

            html << "function resetMap(){\n";

    html << "graphLayer.clearLayers();\n";

    html << "dijkstraLayer.clearLayers();\n";

    html << "mstLayer.clearLayers();\n";

    html << "document.getElementById('info').innerHTML='';\n";

    html << "}\n\n";

        //========================================
    // ICON MOBIL
    //========================================

    html << "let carIcon=L.icon({";

    html << "iconUrl:'https://cdn-icons-png.flaticon.com/512/744/744465.png',";

    html << "iconSize:[40,40],";

    html << "iconAnchor:[20,20]";

    html << "});\n\n";

        html << "let carMarker=null;\n";
    html << "let animationIndex=0;\n";
    html << "let animationTimer=null;\n\n";

    //========================================
    // ANIMASI MOBIL
    //========================================

    html << "function playCar(){\n";

    html << "if(dijkstraPath.length==0)return;\n";

    html << "if(carMarker!=null){\n";
    html << "map.removeLayer(carMarker);\n";
    html << "}\n";

    html << "animationIndex=0;\n";

    html << "carMarker=L.marker(points[dijkstraPath[0]],{icon:carIcon}).addTo(map);\n";

    html << "moveCar();\n";

    html << "}\n\n";

        html << "function moveCar(){\n";

    html << "if(animationIndex>=dijkstraPath.length-1)return;\n";

    html << "\n";

    html << "let start=points[dijkstraPath[animationIndex]];\n";

    html << "let finish=points[dijkstraPath[animationIndex+1]];\n";

    html << "\n";

    html << "let step=0;\n";

    html << "let totalStep=50;\n";

    html << "\n";

    html << "animationTimer=setInterval(function(){\n";

    html << "\n";

    html << "let lat=start[0]+(finish[0]-start[0])*step/totalStep;\n";

    html << "let lng=start[1]+(finish[1]-start[1])*step/totalStep;\n";

    html << "\n";

    html << "carMarker.setLatLng([lat,lng]);\n";

    html << "\n";

    html << "step++;\n";

    html << "\n";

    html << "if(step>totalStep)\n";

    html << "{\n";

    html << "clearInterval(animationTimer);\n";

    html << "animationIndex++;\n";

    html << "moveCar();\n";

    html << "}\n";

    html << "\n";

    html << "},30);\n";

    html << "\n";

    html << "}\n\n";

        html << "function resetMap(){\n";

html << "graphLayer.clearLayers();\n";
html << "dijkstraLayer.clearLayers();\n";
html << "mstLayer.clearLayers();\n";

html << "if(animationTimer!=null)\n";
html << "clearInterval(animationTimer);\n";

html << "if(carMarker!=null){\n";
html << "map.removeLayer(carMarker);\n";
html << "carMarker=null;\n";
html << "}\n";

html << "document.getElementById('info').innerHTML='';\n";

html << "}\n\n";

        

            //========================================
    // DISTANCE MATRIX
    //========================================

    html << "let matrix='<table>';\n";

    html << "matrix+='<tr><th></th>';\n";

    html << "for(let i=0;i<codes.length;i++)\n";

    html << "{\n";

    html << "matrix+='<th>'+codes[i]+'</th>';\n";

    html << "}\n";

    html << "matrix+='</tr>';\n";

        html << "for(let i=0;i<points.length;i++){\n";

    html << "matrix+='<tr>';\n";

    html << "matrix+='<th>'+codes[i]+'</th>';\n";

    html << "\n";

    html << "for(let j=0;j<points.length;j++){\n";

    html << "let value='-';\n";

    html << "\n";

    html << "graphEdges.forEach(function(e){\n";

    html << "if((e.from==i&&e.to==j)||(e.from==j&&e.to==i))\n";

    html << "{\n";

    html << "value=e.weight;\n";

    html << "}\n";

    html << "});\n";

    html << "\n";

    html << "matrix+='<td>'+value+'</td>';\n";

    html << "}\n";

    html << "\n";

    html << "matrix+='</tr>';\n";

    html << "}\n";

    html << "\n";

    html << "matrix+='</table>';\n";

    html << "\n";

    html << "document.getElementById('table').innerHTML=matrix;\n";

        html << "\n";

      //========================================
    // FIT MAP
    //========================================

    html << "map.fitBounds(L.polyline(points).getBounds());\n";

    //========================================
    // PENUTUP SCRIPT
    //========================================

    html << "</script>\n";

    //========================================
    // PENUTUP HTML
    //========================================

    html << "</body>\n";
    html << "</html>\n";

    html.close();

    cout << "\n=========================================\n";
    cout << "HTML berhasil dibuat.\n";
    cout << "File : " << fileName << endl;
    cout << "=========================================\n";
}