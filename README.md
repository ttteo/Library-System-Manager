# Library System Manager

Applicazione Desktop per la Gestione di Collezioni Multimediali

**Autore**: Matteo Arcandi - Matricola 2084625
**Anno Accademico**: 2024/2025

## Descrizione

Library System Manager è un'applicazione desktop completa sviluppata interamente in C++ e Qt Framework, progettata per la gestione avanzata di collezioni multimediali eterogenee. L'applicazione consente agli utenti di catalogare, organizzare e gestire diverse tipologie di contenuti multimediali attraverso un'interfaccia grafica moderna e intuitiva.

Il sistema supporta la gestione di:
- **Film**: con genere, regista e durata
- **Musica**: con genere, cantante/artista e durata
- **Podcast**: con autori, episodi e data di pubblicazione
- **Articoli**: scientifici e politici con rivista e autore

## Caratteristiche Principali

- **Architettura Orientata agli Oggetti**: Gerarchia di classi basata su polimorfismo per sostituzione
- **Pattern Model/View**: Separazione netta tra logica dati e presentazione
- **Persistenza JSON**: Sistema di salvataggio e caricamento dati in formato JSON
- **Ricerca in Tempo Reale**: Filtraggio testuale case-insensitive su titolo e descrizione
- **Filtraggio per Categoria**: Navigazione intuitiva per tipologia di media
- **Gestione Immagini**: Supporto per copertine e foto (PNG, JPG, JPEG)
- **Interfaccia Responsiva**: Layout adattivo con visualizzazione a icone

## Architettura del Progetto

### Modello Logico

Il sistema si basa su una gerarchia di ereditarietà centrata sulla classe astratta `Media`:

```
Media (classe base astratta)
├── Film
├── Musica
├── Podcast
└── Articolo (classe base astratta)
    ├── Scientifico
    └── Politico
```

La classe `Media` definisce metodi virtuali puri per:
- `toJson()`: serializzazione polimorfa per persistenza
- `displayInfo()`: visualizzazione differenziata per tipo

### Pattern Model/View

- **MediaListModel**: eredita da `QAbstractListModel`, gestisce la collezione di media e le operazioni CRUD
- **MediaFilterProxyModel**: eredita da `QSortFilterProxyModel`, implementa filtraggio per categoria e ricerca testuale
- **MainWindow**: coordina l'interfaccia con vista a icone, sidebar categorie, toolbar e barra di ricerca

## Tecnologie Utilizzate

- **Linguaggio**: C++17
- **Framework**: Qt 5/6 (Core, GUI, Widgets)
- **Build System**: qmake
- **Formato Dati**: JSON (QJsonDocument, QJsonArray, QJsonObject)

## Requisiti di Sistema

- Qt Framework 5.x o 6.x
- Compilatore C++ con supporto C++17
- qmake

## Compilazione ed Esecuzione

### Linux/macOS

```bash
cd Library_System_Manager
qmake Library_System_Manager.pro
make
./Library_System_Manager
```

### Windows

```bash
cd Library_System_Manager
qmake Library_System_Manager.pro
nmake           # oppure mingw32-make con MinGW
Library_System_Manager.exe
```

### Qt Creator

1. Apri Qt Creator
2. File → Open File or Project
3. Seleziona `Library_System_Manager.pro`
4. Configura il kit di compilazione
5. Build → Run

## Utilizzo

### Funzionalità Base

1. **Caricamento Libreria**: Al primo avvio viene caricata una libreria di esempio
2. **Apertura File**: File → Open (Ctrl+O) per caricare un file JSON esistente
3. **Salvataggio**: File → Save (Ctrl+S) per salvare la libreria corrente
4. **Aggiunta Media**: Toolbar o menu per aggiungere nuovi contenuti
5. **Modifica/Rimozione**: Seleziona un elemento e usa i pulsanti dedicati

### Navigazione e Ricerca

- **Filtraggio per Categoria**: Usa la sidebar laterale per selezionare Film, Musica, Podcast o Articoli
- **Ricerca Testuale**: Digita nella barra di ricerca per filtrare in tempo reale
- **Dettagli Media**: Doppio click su un elemento per visualizzare le informazioni complete

### Scorciatoie da Tastiera

- `Ctrl+O`: Apri file JSON
- `Ctrl+S`: Salva libreria

## Struttura del Codice

```
Library_System_Manager/
├── media.h/cpp                    # Classe base astratta
├── film.h/cpp                     # Specializzazione Film
├── musica.h/cpp                   # Specializzazione Musica
├── podcast.h/cpp                  # Specializzazione Podcast
├── articolo.h/cpp                 # Classe base astratta Articolo
├── scientifico.h/cpp              # Articoli scientifici
├── politico.h/cpp                 # Articoli politici
├── mainwindow.h/cpp/ui            # Finestra principale
├── medialistmodel.h/cpp           # Model personalizzato
├── mediafilterproxymodel.h/cpp    # Proxy model per filtraggio
├── mediadialog.h/cpp              # Dialog aggiunta/modifica
├── mediadetaildialog.h/cpp        # Dialog visualizzazione dettagli
├── main.cpp                       # Entry point
└── Library_System_Manager.pro     # File di progetto Qt
```

## Polimorfismo e Design Patterns

Il progetto implementa quattro strategie di polimorfismo non banale:

1. **Serializzazione Polimorfa**: Ogni sottoclasse implementa `toJson()` con logica specifica, includendo un campo "type" per la deserializzazione via pattern Factory

2. **Visualizzazione Differenziata**: Il metodo `displayInfo()` ottimizza la presentazione delle informazioni rilevanti per ogni tipo di media

3. **Differenziazione Runtime**: Uso di `dynamic_cast` per determinare icone appropriate (pellicola, note musicali, microfono, libro)

4. **Filtraggio Polimorfo**: Il sistema raggruppa intelligentemente ArticoloScientifico e ArticoloPolitico sotto la categoria "Articoli"

## Sistema di Persistenza

I dati vengono salvati in formato JSON. Ogni media include:
- Campi comuni: titolo, anno pubblicazione, descrizione, percorso foto
- Campi specifici per tipo
- Campo "type" per identificazione durante la deserializzazione

Il sistema implementa:
- Validazione formato JSON
- Gestione robusta degli errori
- Pattern Factory per istanziazione corretta delle classi

## Documentazione Aggiuntiva

Per approfondimenti su architettura, scelte implementative e polimorfismo, consultare il file `relazioneLSM.pdf` nella directory principale del progetto.

## Rendicontazione Ore

| Attività | Ore Previste | Ore Effettive |
|----------|--------------|---------------|
| Analisi e progettazione | 8 | 10 |
| Implementazione modello | 12 | 14 |
| Studio Qt Framework | 6 | 12 |
| Interfaccia grafica | 15 | 20 |
| Sistema persistenza | 5 | 6 |
| Testing e validazione | 8 | 10 |
| Documentazione | 4 | 5 |
| **Totale** | **58** | **77** |

## Licenza

Questo progetto è stato sviluppato come parte del corso di Programmazione a Oggetti.
