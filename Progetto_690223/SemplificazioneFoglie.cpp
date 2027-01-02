#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "LetturaGrafo.hpp"
#include <chrono>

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

//copie del grafo per applicare la seconda strategia
GrafoPesato G_b;
vector<string> vettore_b;
unordered_map<string, int> id_b;
vector<bool> terminali_b;
vector<double> potenziali_b;
vector<int> gradi; //grado dei nodi
vector<int> candidati; //indice dei nodi che sono candidati all'eliminazione

// --- VISITE GRAFO E SEMPLIFICAZIONE --------------------------------------------

void aggiustaLista(int &index, GrafoPesato &P){ //ripulisce le liste di adiacenza dagli archi che puntano a nodi da eliminare
    for (int i=0; i < P.size(); i++){
        for (int j=0; j<P[i].size(); j++){
            if (P[i][j].first == index){
                P[i].erase(P[i].begin() + j);
                j--;
            }
            else if (P[i][j].first > index){
                P[i][j].first--;
            }
        }
    }
}

void eliminaNodo(int index, GrafoPesato &J, vector<string> &vect, unordered_map<string, int> &umap, vector<bool> &terms, vector<double> &pots){ 
    changed = true;
    cout << "Nodo " << vect[index] << " eliminato" << endl;

    aggiustaLista(index, J);
    J.erase(J.begin() + index);
    umap.erase(vect[index]);
    vect.erase(vect.begin() + index);
    terms.erase(terms.begin() + index);
    pots.erase(pots.begin() + index);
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
                eliminaNodo(index, G, vettore, id, terminali, potenziali);
                index--; //eliminando un elemento, gli altri scorrono indietro: se non contrasti l'incremento di index dovuto al ciclo for passi un elemento
            }/*
            else{
                cout << "Foglia terminale " << vettore[index] << endl;
            }*/
        }/*
        else{
            cout << "Nodo (non foglia) " << vettore[index] << " trovato" << endl; 
        }*/
    }
}

bool aggiornaCandidati(){ //aggiorna la lista dei candidati inserendoci foglie non terminali
    for (int i=0; i < gradi.size(); i++){
        if (gradi[i] == 1 || (gradi[i]==3 && (G_b[i][0].first == i || G_b[i][1].first == i || G_b[i][2].first == i))){ 
            /*il nodo a cui è associata la lista in posizione index è una foglia 
            (un solo arco o quello+un cappio, che essendo un grafo non orientato vale due*/
            //cout << "Foglia trovata! " << vettore_b[i] << endl;
            if (!terminali_b[i]){ //se le foglie non sono terminali vengono eliminate
                cout << "Foglia non terminale " << vettore_b[i] << " trovata" << endl; 
                candidati.push_back(i);
            }
        }
    }/*
    cout << endl << "Candidati: " << endl;
    for (int j: candidati){
        cout <<  "Elemento " << j << ", " << vettore_b[j] << endl;
    }*/
    return candidati.empty(); //true se candidati è vuoto
}

void aggiustaGradi(int index){
    for (int i=0; i < G_b.size(); i++){
        for (int j=0; j<G_b[i].size(); j++){
            if (G_b[i][j].first == index){
                gradi[i]--;
            }
        }
    }  
}

void eliminaCandidati(){
    while(!candidati.empty()){
        int index = candidati[0];
        cout << endl << "Candidati: " << endl;
        for (int j: candidati){
            cout <<  "Elemento " << j << ", " << vettore_b[j] << endl;
        }
        cout << endl << "Sto eliminando l'elemento " << vettore_b[index] << ", " << index << endl; 
        aggiustaGradi(index);
        eliminaNodo(index, G_b, vettore_b, id_b, terminali_b, potenziali_b);
        candidati.erase(candidati.begin());
        gradi.erase(gradi.begin() + index);
        for (int j=0; j<candidati.size(); j++){
            candidati[j]--;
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
    
    G_b = G;
    vettore_b = vettore;
    id_b = id;
    terminali_b = terminali;
    potenziali_b = potenziali;

    //---------------------------------------------------------------------------------

    cout << endl << endl << "----- STRATEGIA 1: scansioni ripetute -----" << endl;
    cout << "Complessita' prevista: ...." << endl;
    auto start = chrono::high_resolution_clock::now();  // tempo d'inizio
    while (changed){
        identificaFoglia();
    }
    auto stop = chrono::high_resolution_clock::now();    // tempo di fine
    auto durata = chrono::duration_cast<chrono::microseconds>(stop - start);
    cout << endl << "---- Grafo Risultante ----" << endl;
    stampaGrafo();
    cout << endl << "Tempo di esecuzione: " << durata.count() << " us" << endl;

    //---------------------------------------------------------------------------------

    cout << endl << endl << "STRATEGIA 2: aggiornamento dei gradi" << endl;
    cout << "Complessita' prevista: ...." << endl;
    auto start2 = chrono::high_resolution_clock::now();  // tempo d'inizio
    
    for (int i=0; i<G_b.size(); i++){
        gradi.push_back(G_b[i].size()); //inizializzazione vettore che mantiene il grado dei nodi
    }
    bool finished = false;
    while(!finished){
        /*cout << endl << endl << "-----------------------------------------" << endl << "Gradi: " << endl;
        for (int i=0; i<gradi.size(); i++){
            cout << "Elemento " << vettore_b[i] << ", grado " << gradi[i] << endl;
        }*/
        finished = aggiornaCandidati();
        eliminaCandidati();
    }

    auto stop2 = chrono::high_resolution_clock::now();    // tempo di fine
    auto durata2 = chrono::duration_cast<chrono::microseconds>(stop2 - start2);
    cout << endl << "---- Grafo Risultante ----" << endl;
    stampaGrafo(G_b, vettore_b, id_b, terminali_b, potenziali_b);
    cout << endl << "Tempo di esecuzione: " << durata2.count() << " us" << endl;;

    //---------------------------------------------------------------------------------
    return 0;
}