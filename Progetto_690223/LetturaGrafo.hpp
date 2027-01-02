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

GrafoPesato G; /* contiene le liste di adiacenza: per ogni nodo contiene un vettore che ha coppie secondo_nodo-peso_arco. 
Il secondo nodo è rappresentato da un intero, quindi è l'indice a cui corrisponde il nodo dentro vettore */

vector<string> vettore; //vector of strings: for every index (id), we have a string (node)!

unordered_map<string, int> id; //associates for every string an index (inverse of the vector)

vector<bool> terminali; //vettore che mantiene l'informazione sulla terminalità dei nodi

vector<double> potenziali; //vettore che mantiene il potenziale a cui si trovano i nodi

int N; // #nodes
int M; // #archi


// --- LETTURA FILE E COSTRUZIONE GRAFO ------------------------------------------

void pushing(string x){ //if the node x is not in the map, appends it to everything useful (map, vector, graph)
    if (id.count(x) == 0){ //checks if the node is or isn't already there
            id[x] = N++; //here, id[x] assumes N and then N gets incremented
            vettore.push_back(x);
            terminali.push_back(false);
            potenziali.push_back(0);
            G.emplace_back(); //adds an empty element to the end of the graph
        }
}

bool letturaFile(const char* nomeFile, bool orientato = false){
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
        pushing(campo); //aggiungi il nodo campo al vettore
        u = id[campo]; //dentro u metti l'indice che corrisponde al nodo campo, sia per G che per vettore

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
    }

    return true;
}

void assegnazioneTerminali(){
    //assegnazione arbitraria per il momento
    terminali[0] = true;
    potenziali[0] = 5;
    terminali.back() = true;
    potenziali.back() = 0;
}

// --- STAMPA DEL GRAFO CREATO ---------------------------------------------------------
void stampaGrafo(){
    cout << endl << "-- Matrice di adiacenza --" << endl;
    for (int index=0; index < G.size(); index++){
        if (terminali[index]){
            cout << endl << "Elemento terminale: " << vettore[index] << ", fissato a " << potenziali[index] << " V" << endl;
        }
        else{ 
            cout << endl << "Elemento " << vettore[index] << endl; 
        }
        for (int i=0; i < G[index].size(); i++){
            cout << vettore[index] << "-" << vettore[G[index][i].first] << ": " << G[index][i].second << " ohm" << endl;
        }
    }
    cout << "-----------------------------------" << endl;
}

void stampaGrafo(GrafoPesato H, vector<string> vec, unordered_map<string, int> um, vector<bool> term, vector<double> pot){
    cout << endl << "-- Matrice di adiacenza --" << endl;
    for (int index=0; index < H.size(); index++){
        if (term[index]){
            cout << endl << "Elemento terminale: " << vec[index] << ", fissato a " << pot[index] << " V" << endl;
        }
        else{ 
            cout << endl << "Elemento " << vec[index] << endl; 
        }
        for (int i=0; i < H[index].size(); i++){
            cout << vec[index] << "-" << vec[H[index][i].first] << ": " << H[index][i].second << " ohm" << endl;
        }
    }
    cout << "-----------------------------------" << endl;
}