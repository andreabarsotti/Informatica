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
void identificaFoglia(){ //trova foglie

}

void eliminaFoglia(){ //se le foglie non sono terminali vengono eliminate

}

// --- MAIN ----------------------------------------------------------------------
int main(){

    letturaFile("dati/rurale_estratto.csv"); //funzione dichiarata in LetturaGrafo.hpp
    

    return 0;
}