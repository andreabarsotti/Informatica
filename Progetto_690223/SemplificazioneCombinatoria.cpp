#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "LetturaGrafo.hpp"

using namespace std;

// --- VARIABILI GLOBALI ---------------------------------------------------------
/*
using GrafoPesato = vector<vector<pair<int, double>>>; 
GrafoPesato G;
vector<string> vettore; //vector of strings: for every index (id), we have a string (node)!
unordered_map<string, int> id; //associates for every string an index (inverse of the vector)
int N; // #nodes
int M; // #archi
*/
bool changed = true; //variabile che determina se è stato semplificato qualcosa
vector<int> parent;
vector<int> ciclo;

// --- VISITE GRAFO E SEMPLIFICAZIONE --------------------------------------------

void aggiustaLista(int &index){ //ripulisce le liste di adiacenza dagli archi che puntano a nodi da eliminare
    for (int i=0; i < G.size(); i++){
        for (int j=0; j<G[i].size(); j++){
            if (G[i][j].first == index){
                G[i].erase(G[i].begin() + j);
                j--;
            }
            else if (G[i][j].first > index){
                G[i][j].first--;
            }
        }
    }
}

void eliminaNodo(int index){ 
    changed = true;
    cout << "Nodo " << vettore[index] << " eliminato" << endl;

    aggiustaLista(index);
    G.erase(G.begin() + index);
    id.erase(vettore[index]);
    vettore.erase(vettore.begin() + index);
    terminali.erase(terminali.begin() + index);
    potenziali.erase(potenziali.begin() + index);
}

void identificaFoglia(){ //trova foglie
    changed = false;
    cout << endl << "-----------------------------------" << endl;
    for (int index=0; index < G.size(); index++){
        if (G[index].size() == 1 || (G[index].size()==3 && (G[index][0].first == index || G[index][1].first == index || G[index][2].first == index))){ 
            /*il nodo a cui è associata la lista in posizione index è una foglia 
            (un solo arco o quello+un cappio, che essendo un grafo non orientato vale due*/

            if (!terminali[index]){ //se le foglie non sono terminali vengono eliminate
                cout << "Foglia non terminale " << vettore[index] << " - "; 
                eliminaNodo(index);
                index--; //eliminando un elemento, gli altri scorrono indietro: se non contrasti l'incremento di index dovuto al ciclo for passi un elemento
            }
            else{
                cout << "Foglia terminale " << vettore[index] << endl;
            }
        }/*
        else{
            cout << "Nodo (non foglia) " << vettore[index] << " trovato" << endl; 
        }*/
    }
    cout << endl << "-----------------------------------" << endl;
}

void aggiustaCiclo(int index){
    /*durante l'eliminazione di un ciclo, gli elementi che nel grafo sono stati salvati dopo l'eliminato 
    /devono slittare indietro di uno per restare coerenti col resto*/
    for (int i=0; i<ciclo.size(); i++){
        if (ciclo[i] == index) ciclo.erase(ciclo.begin()+i);
    }

    for (int i=0; i<ciclo.size(); i++){
        if (ciclo[i] >= index){
            ciclo[i]--;
        }
    }
}

void eliminaCiclo(){ //elimina il ciclo trovato
    bool first = true; //bisogna saltare il primo elemento del ciclo, è connesso al resto del grafo
    cout << endl << "-----------------------------------" << endl << "Ciclo non terminale trovato: " << endl;
    for (auto index = ciclo.rbegin(); index != ciclo.rend(); index++){
        cout << *index << " - " << vettore[*index] << " -- ";
    }
    cout << endl;
    for (auto index = ciclo.rbegin(); index != ciclo.rend(); index++){
        if (first){
            first = false;
        }
        else{
            cout << *index << endl;
            /*cout << endl << endl << "--- Breakpoint 1 ------------------ " << endl;
            cout << "index: " << *index << endl;
            for (int i=0; i<ciclo.size(); i++){
                cout << "Elemento del ciclo: " << vettore[ciclo[i]] << " - " << ciclo[i] << endl;}*/
            eliminaNodo(*index);
            aggiustaCiclo(*index); //qui mi serve sempre il valore corretto di index, ma elimina nodo me lo abbassa di uno
            /*cout << endl << endl << "--- Breakpoint 2 ------------------ " << endl;
            cout << "index: " << *index << endl;
            for (int i=0; i<ciclo.size(); i++){
                cout << "Elemento del ciclo: " << vettore[ciclo[i]] << " - " << ciclo[i] << endl;}*/
        }        
    }
    cout << "-----------------------------------" << endl;
}

bool dfs(int v, vector<vector<pair<int, double>>> &G, vector<bool> &visited, int par){
    visited[v] = true;
    parent[v] = par;

    for (pair<int, double> p : G[v]){
        int i = p.first;

        if (!visited[i]){
            //cout << "Figlio " << vettore[i] << endl;
            parent[i] = v;
            if (dfs(i, G, visited, v))
                return true;
        }
        else if (i != par){
            // Back edge v -- i: reconstruct the cycle
            vector<int> cyc;
            cyc.push_back(v);

            int cur = v;
            while (cur != i){
                cur = parent[cur];
                if (cur == -1) break;   // safety guard
                cyc.push_back(cur);
            }

            // Accept only if every node in the cycle is non-terminal
            bool allNonTerminal = true;
            for (int node : cyc){
                if (terminali[node]){
                    allNonTerminal = false;
                    break;
                }
            }

            if (allNonTerminal){
                ciclo = cyc;   // save the indexes
                return true;
            }
        }
    }

    return false;
}

bool identificaCiclo(){
    changed = false;
    int V = G.size();

    vector<bool> visited(V, false);
    parent.assign(V, -1);
    ciclo.clear();

    for (int u = 0; u < V; u++){
        if (!visited[u]){
            //cout << endl << "--- Guardo il nodo " << vettore[u] << " -----------------" << endl;
            if (dfs(u, G, visited, -1)){
                return true;
            }
        }
    }

    return false;
}

// --- MAIN ----------------------------------------------------------------------
int main(){
    /*string fileName;
    cout << "Inserire nome del file CSV (dati/nomefile.csv): ";
    cin >> fileName;
    letturaFile(fileName); //funzione dichiarata in LetturaGrafo.hpp*/
    letturaFile("dati/prova.csv");
    assegnazioneTerminali();
    while (changed){
        stampaGrafo(); //funzione dichiarata in LetturaGrafo.hpp
        identificaFoglia();
        stampaGrafo(); //funzione dichiarata in LetturaGrafo.hpp
        if (identificaCiclo()){
            eliminaCiclo();
        }
    }
    cout << endl << endl << endl << "----- GRAFO FINALE -----" << endl << endl;
    stampaGrafo();
    return 0;
}