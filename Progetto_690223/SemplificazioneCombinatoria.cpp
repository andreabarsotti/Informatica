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

// --- VISITE GRAFO E SEMPLIFICAZIONE --------------------------------------------
void eliminaFoglia(int &index){ //se le foglie non sono terminali vengono eliminate
    cout << "Foglia " << vettore[index] << " eliminata" << endl;
    G.erase(G.begin() + index);
    vettore.erase(vettore.begin() + index);
    //id.erase(index);
    terminali.erase(terminali.begin() + index);
    potenziali.erase(potenziali.begin() + index);
    index--; //eliminando un elemento, gli altri scorrono avanti: se non contrasti l'incremento del for scarti un elemento
}

void identificaFoglia(){ //trova foglie
    for (int index=0; index < G.size(); index++){
        if (G[index].size() == 1 || (G[index].size()==3 && (G[index][0].first == index || G[index][1].first == index || G[index][2].first == index))){ 
            /*il nodo a cui è associata la lista in posizione index è una foglia 
            (un solo arco o quello+un cappio, che essendo un grafo non orientato vale due*/
            cout << "Foglia " << vettore[index] << ": lista di adiacenza di dimensione "<< G[index].size() << endl; 
            if (!terminali[index]){
                eliminaFoglia(index);
            }
        }
        else{
            cout << "Elemento (non foglia) " << vettore[index] << " trovato" << endl; 
        }
    }
}

// --- MAIN ----------------------------------------------------------------------
int main(){
    /*string fileName;
    cout << "Inserire nome del file CSV (dati/nomefile.csv): ";
    cin >> fileName;
    letturaFile(fileName); //funzione dichiarata in LetturaGrafo.hpp*/
    letturaFile("dati/rurale_estratto.csv");
    assegnazioneTerminali();
    stampaGrafo(); //funzione dichiarata in LetturaGrafo.hpp
    identificaFoglia();
    return 0;
}