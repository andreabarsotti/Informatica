# Documento di Progetto 690223
Andrea Barsotti, matricola 690223

## Scopo del progetto
Il progetto consiste nella produzione di un metodo per studiare e semplificare reti di resistenze, trovando anche resistenze equivalenti: le cose essenziali da fare sono saper leggere una rete di resistenze, saperla semplificare in due strategie (semplificazione combinatoria da un grafo e semplifciazione numerica dalla risoluzione del sistema lineare associato) e confrontare le due strategie studiandone anche il costo.

## Uso dell'AI
Essendo consentito, mi sono fatto affiancare da un progetto Perplexity. Come file di contesto/fonte ho assegnato il pdf del progetto, mentre come istruzioni una variante dell'AI_tutor.md proposto in classe e visibile nel repo. Dove utile, includerò anche le conversazioni con l'AI.

## Prima idea di implementazione 
La mia prima idea di implementazione consiste nel dividere il progetto in quattro codici.

### LetturaGrafo.cpp
Piccolo codice C++ staccato dal resto che sia in grado di leggere le reti nel formato .csv proposto, in modo da poterlo includere in altri codici snellendo il progetto. Da capire ancora se deve essere un .cpp o un .hpp

### StudioGrafo.cpp
Codice C++ che implementa la lettura del grafo e effettua la semplificazione combinatoria richiesta.

### SistemaLineare.py
Codice Python (probabilmente inserito in un Notebook Jupyter) che risolve sistemi lineari, sfruttabile in entrambe le strategie proposte.

### Visualizzatore.py
Codice Python (probabilmente inserito in un Notebook Jupyter) che visualizza gli esiti degli studi.
