# Documento di Progetto 690223
Andrea Barsotti, matricola 690223

<details>

<summary> <b><u> <font size="+2"> Scopo del progetto </font> </u> </b> </summary>

Il progetto consiste nella produzione di un metodo per studiare e semplificare reti di resistenze unendo C++ e Python.

Le attività da svolgere sono:
### 1. Calcolo di resistenze equivalenti
Da fare in Python, poi da verificare su alcuni circuiti.
### 2. Semplificazione elettrica
Capire quali rami/maglie di una rete possono essere eliminati senza cambiare la resistenza equivalente finale. Linguaggio a scelta.
### 3. Semplificazione combinatoria
In C++, eliminazione di foglie, cicli non terminali e archi dove non passa corrente. Per le foglie paragonare (costi e tempi) due strategie: scansioni ripetute e aggiornamento costante dei gradi.
### 4. Confronto A/B + orientamento/rappresentazione
<figure>
  <img src="images/Strategie.png" alt="Strategie" style="width:50%">
  <figcaption>Strategie proposte per lo studio delle reti di resistenze.</figcaption>
</figure>
Implementare queste due strategie e verificare che producano gli stessi risultati. Orientare il grafo ridotto nel verso delle correnti e verificarne la validità.

### 5. Esperimento sul ponte di Wheatstone

### 6. Generazione pseudo-casuale di reti
Aggiungere a una rete data alcuni archi.

## Uso dell'AI
Essendo consentito, mi sono fatto affiancare da un progetto Perplexity. Come file di contesto/fonte ho assegnato il pdf del progetto, mentre come istruzioni una variante dell'AI_tutor.md proposto in classe e visibile nel repo. Dove utile, includerò anche le conversazioni con l'AI.
</details>
<br>
<br>

# Svolgimento

<details>

<summary> <b><u> <font size="+1"> Prima idea di implementazione </font> </u> </b> </summary>
La mia prima idea di implementazione consiste nel dividere il progetto nei seguenti codici.

### ResistenzeEquivalenti.ipynb
Codice Python che data una rete di resistenze fornisce la resistenza equivalente (per le attività 1 e 2).

### SemplificazioneElettrica.ipynb 
Codice Python che controlla quali rami/maglie possono essere tolti senza modificare la resistenza equivalente (riutilizza anche il codice precedente `ResistenzeEquivalenti.ipynb`), per l'attività 2. Scelto Python proprio per la possibilità di riutilizzare il codice precedente.

### LetturaGrafo.hpp
Piccolo codice header C++ che sia in grado di leggere le reti nel formato .csv proposto, in modo da poterlo includere in altri codici snellendo il progetto.

### SemplificazioneCombinatoria.cpp
Codice C++ che implementa la lettura del grafo ed effettua la semplificazione combinatoria richiesta (attività 3).

### SistemaLineare.ipynb
Codice Python che risolve sistemi lineari, riutilizza i codici precedenti (attività 4).

### Visualizzatore.ipynb
Codice Python che visualizza gli esiti degli studi dell'attività 4.

### Orientamento.cpp
File C++ che, una volta risolto il sistema, orienta il grafo nel verso delle correnti (attività 4)

### Wheatstone.ipynb 
Codice Python che effettua l'esperimento di Wheatstone (attività 5). Scelto Python proprio per la possibilità di riutilizzare il codice precedente.

### RetiPseudoCasuali.cpp
Codice C++ che aggiunge a una rete data degli archi pseudocasuali (attività 6). Scelto C++ per la possibilità di riutilizzare l'header precedente.

### Osservazioni
Mancano ancora da definire alcune parti dell'attività 4

</details>

<details>

<summary> <b><u> <font size="+1"> Sviluppo cronologico del codice </font> </u> </b> </summary>

Per il file `LetturaGrafo.hpp`, ho sostanzialmente preso il codice scritto a lezione. Dopo aver capito come viene effettivamente implementato un grafo, ho notato che non ci sono controlli che evitano, in un grafo non orientato, di inserire due volte un arco riflessivo (u-u). E' un caso limite, ma inizialmente ho lasciato il codice invariato. Ho aggiunto una funzione che stampa la lista di adiacenza, in modo da controllare che il grafo sia stato implementato correttamente. <br>
Mi sono quindi messo a lavorare al codice `SemplificazioneCombinatoria.cpp`: devo eliminare tutte le parti "inutili" del grafo come foglie, maglie senza nodi terminali collegate al resto per un solo nodo, o archi dove non passa corrente. Una foglia è un nodo u per cui G[u] (che contiene coppie (v,peso arco u-v)) contiene soltanto una coppia nodo-peso (o gli archi riflessivi). Prima di procedere alla semplificazione, però, bisogna capire come scegliere i nodi terminali. <br>
Per farlo ho deciso di creare due vettori: un vettore di valori booleani che identifica alcuni nodi come terminali (connessi a terra o a potenziale fissato rispetto alla terra), e un secondo vettore di double che assumerà i valori dei potenziali ai vari nodi (banale per terminali). Ho inserito l'assegnazione di questi vettori in una nuova funzione dentro `LetturaGrafo.hpp`. Per cominciare a poter controllare il corretto funzionamento del codice ho assegnato al primo nodo inserito un valore fissato di 5V, e all'ultimo 0V. <br>
Sono partito con l'eliminazione delle foglie, mentre per l'identificazione dei cicli ho usato una dfs. <br>
Ho deciso di suddividere il codice nuovamenente: `SemplificazioneCombinatoria.cpp` contiene solo l'eliminazione delle foglie per scansioni ripetute, e in più tratta le altre condizioni semplificabili (come detto prima). `SemplificazioneFoglie.cpp`, invece, implementa soltanto le due strategie per le foglie e paragona tempi e costi delle due versioni. <br>
Ho aggiunto una forma di overloading alla funzione <i>stampaGrafo</i> di `LetturaGrafo.hpp`: se non vengono specificati parametri stampa il grafo globale, altrimenti stampa cosa viene passato.
</details>

## Versione finale - linee guida, analisi, commenti

<details> 
<summary> <u> <font size="+1"> C++ </font> </u>  </summary>

<br>

#### LetturaGrafo.hpp
* <b>Input.</b> Niente. La funzione `letturaFile` che contiene richiede un nome del file CSV organizzato nella maniera proposta nell'assegnamento: prima riga con descrizione, altre righe con `x1:y1:z1,x2:y2:z2,peso`
* <b>Output.</b> Niente. La funzione `letturaFile` che contiene produce tre oggetti per rappresentare un grafo in C++: `G`, vettore di vettori di coppie int,double (ogni elemento di G è la lista di adiacenza, fatta da coppie nodo-peso dell'arco); `vettore`, un vettore di stringhe che contiene i nomi dei nodi; `id`, una unordered map che associa l'indice al nome dei nodi; `terminali`, vettore di booleani che indica se ogni nodo è terminale o meno; `potenziali`, vettore di double che indica il potenziale di ogni nodo (sensato solo per i terminali, per ora). La funzione `stampaGrafo` usa gli oggetti creati per stampare uno schema del grafo (forma di overloading: dove non specificato, stampa il grafo globale che sta venendo semplificato, altrimenti stampa cosa gli viene mandato in ingresso).
* <b>Condizioni da verificare.</b> 
* <b>Strutture dati e costo atteso.</b> 
* <b>Test.</b> 

#### SemplificazioneFoglie.cpp
* <b>Input.</b> Nome di un file CSV organizzato nella maniera proposta nell'assegnamento: prima riga con descrizione, altre righe con `x1:y1:z1,x2:y2:z2,peso`
* <b>Output.</b> Grafo ridotto eliminando le foglie non terminali (quindi oggetto G delle liste di adiacen), più analisi dei tempi di due strategie: scansioni ripetute e aggiornamento dei gradi.
* <b>Condizioni da verificare.</b> 
* <b>Strutture dati e costo atteso.</b> 
* <b>Test.</b>

#### SemplificazioneCombinatoria.cpp
* <b>Input.</b> Nome di un file CSV organizzato nella maniera proposta nell'assegnamento: prima riga con descrizione, altre righe con `x1:y1:z1,x2:y2:z2,peso`
* <b>Output.</b> 
* <b>Condizioni da verificare.</b> 
* <b>Strutture dati e costo atteso.</b> 
* <b>Test.</b>  

#### template
* <b>Input.</b> 
* <b>Output.</b> 
* <b>Condizioni da verificare.</b> 
* <b>Strutture dati e costo atteso.</b> 
* <b>Test.</b> 

</details>
