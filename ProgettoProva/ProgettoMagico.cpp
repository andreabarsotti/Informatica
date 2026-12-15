#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// --- VARIABILI GLOBALI ---------------------------------------------------------
using GrafoPesato = vector<vector<pair<int, double>>>; 
GrafoPesato G;
vector<string> vettore; //vector of strings: for every index (id), we have a string (node)!
unordered_map<string, int> id; //associates for every string an index (inverse of the vector)
int N; // #nodes
int M; // #archi



// --- LETTURA FILE E COSTRUZIONE GRAFO ------------------------------------------

void pushing(string x){ //if the node x is not in the map, appends it to everything useful (map, vector, graph)

    if (id.count(x) == 0){ //checks if the node is or isn't already there
            id[x] = N++;
            vettore.push_back(x);
            G.emplace_back(); //adds an empty element to the end of the graph
        }
}

bool letturaFile(const char* nomeFile = "dati/rurale_estratto.csv", bool orientato = false){
    //char* is a string, but string is a class so ifstream prefers char*
    N = M = 0;
    ifstream input(nomeFile); //input is the variable name
    string linea; //appoggio dove mettiamo la linea letta

    getline(input, linea); //skipping first line

    while(getline(input, linea)){ //getline returns false when it doesn't read (end of file) 

        //spezziamo la linea nei suoi tre valori
        stringstream inputlinea(linea);
        string campo; //appoggio dove mettiamo un elemento della linea
        int u,v; //nodes

        // --- costruiamo il grafo aggiungendo i nostri campi a vettore/map -------

        //first element of a line (node1)
        getline(inputlinea, campo, ',');
        pushing(campo);
        u = id[campo];

        //second element of a line (node2)
        getline(inputlinea, campo, ',');
        pushing(campo);
        v = id[campo];

        //third element of a line (weight)
        getline(inputlinea, campo, ',');
        double w = stod(campo);
        G[u].push_back(make_pair(v, w));
        M++;
        if(!orientato){
            G[v].push_back(make_pair(u, w));
        }

        cout << u << " -> " << v << ": " << w <<endl;
    }

    return true;
}

// --- QUERY SUL GRAFO -----------------------------------------------------------



// --- MAIN ----------------------------------------------------------------------
int main(){
    char* fileName;
    /*cout << "Inserire nome file: ";
    do {
        cin >> fileName;
    } while (fileName = ' ');
    letturaGrafo(fileName);*/
    letturaFile("dati/rurale_estratto.csv");
    return 0;
}