# Laboratorio C++ — Dai dati di una rete elettrica al grafo

**Durata indicativa** · 70 minuti, a coppie

Una rete di distribuzione può essere descritta da una tabella di tratti di linea. Ogni tratto collega due nodi e ha una resistenza. Oggi userete questi dati per costruire un grafo pesato non orientato, interrogarlo e verificare che la rappresentazione sia corretta.

## Dati e formato

Partite da `dati/rurale_estratto.csv`, un estratto di una rete rurale reale. Ogni riga dopo l’intestazione descrive **un arco**. Il peso è la resistenza complessiva del tratto in ohm. Gli identificativi sono stringhe: per esempio, il nodo Excel `(1,2,0)` è scritto `1:2:0` nel CSV. Questa notazione conserva tutte le componenti dell’identificativo e lascia la virgola come separatore dei campi.

```csv
nodo1,nodo2,resistenza_ohm
0:1:0,1:2:0,0.0618
```

Nel foglio Excel di origine, la resistenza specifica della prima linea è 0,206 Ω/km e la lunghezza è 0,3 km. Il prodotto dà 0,0618 Ω. I CSV contengono già il prodotto per ogni linea. Il grafo usa i collegamenti di bassa tensione e i loro pesi resistivi.

## Attività

### 1. Leggere il CSV · 15 minuti

Leggete il nome del file dalla riga di comando, apritelo con `std::ifstream` e scartate la riga di intestazione. Usate `std::getline` per leggere una riga e per separare i campi con la virgola. Convertite il terzo campo in `double`. Stampate la prima riga letta e il numero di tratte. Segnalate un file non apribile, una riga malformata o una resistenza non positiva.

### 2. Costruire e interrogare il grafo · 20 minuti

Assegnate un indice intero interno a ogni identificativo, per esempio con `std::unordered_map<std::string, int>`. Conservate anche un vettore per risalire dagli indici agli identificativi originali. Usate la stessa rappresentazione del codice della lezione.

```cpp
using GrafoPesato = std::vector<std::vector<std::pair<int, double>>>;
```

Nella lista di adiacenza di un nodo, ogni coppia contiene l’indice intero del vicino (`first`) e la resistenza dell’arco in ohm (`second`). Ogni riga del CSV alimenta due liste, una per ciascun estremo.

Stampate:

- numero di nodi e di archi;
- identificativi dei vicini di `1:2:0` e relative resistenze;
- grado di `1:2:0`, numero di nodi di grado 1 e somma dei gradi.

Controllate che la somma dei gradi sia il doppio del numero di archi. Spiegate perché il controllo è utile anche quando i conteggi sembrano plausibili.

### 3. Visitare il grafo · 15 minuti

Avviate una visita in ampiezza da `0:1:0` con `std::queue`. Stampate il numero di nodi raggiunti e indicate se il grafo è connesso. Usate un vettore di marcatura e decidete in quale momento segnare un nodo come visitato.

Ripetete i conteggi e la visita su `dati/rurale.csv` o su `dati/urbana.csv`, usando lo stesso programma e lo stesso nodo di partenza. Per questa prova basta cambiare il file in ingresso.

### 4. Confrontare due reti · 10 minuti

`dati/cavo.csv` e `dati/linea_aerea.csv` sono due casi teorici. Per entrambi usate `1:0` come punto di partenza. Confrontate i conteggi e i vicini di `1:0`, poi cercate una differenza nei pesi. Se avete tempo, confrontate tutti gli archi con le coppie di estremi in ordine canonico. Quali risultati del vostro programma dipendono solo dai collegamenti?

### Discussione finale · 10 minuti

Mostrate il programma e un riepilogo di due esecuzioni. Una persona spiega la conversione in ohm e l’altra spiega perché un arco produce due voci di adiacenza. Confrontate l’esito di visita con il conteggio totale.

**Estensione facoltativa.** Nell’estratto rurale memorizzate i predecessori durante la visita, ricostruite il cammino da `0:1:0` a `1:4:1` e sommate i pesi dei suoi archi. Spiegate che cosa garantisce una visita in ampiezza sul numero di archi del cammino e perché questa garanzia, in un grafo pesato generale, è distinta dalla minimizzazione della somma dei pesi.

## Fonte e trasformazioni

Schultis, D.-L. e Ilo, A. (2018), *TUWien_LV_TestGrids*, v1, Mendeley Data, DOI 10.17632/hgh8c99tnx.1. I CSV derivano dal foglio `grid data` dei quattro file Excel. Sono stati mantenuti gli estremi delle linee, convertiti gli identificativi e calcolate le resistenze totali moltiplicando la resistenza specifica per la lunghezza. L’estratto rurale contiene dieci tratte del foglio originale. Il dataset è pubblicato con licenza CC BY 4.0. [Dataset](https://doi.org/10.17632/hgh8c99tnx.1) · [Licenza](https://creativecommons.org/licenses/by/4.0/)
