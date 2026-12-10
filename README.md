# Orbita Zero

Un gioco 2D di razzi e industria spaziale, scritto in C++ con la libreria `immediate2d.h`.

Il giocatore costruisce razzi e sonde, li lancia in orbita attorno al pianeta **Terra Nova**, scatta foto, raccoglie dati e li riporta a casa, via radio oppure atterrando.

## Stato del progetto

Il progetto è in sviluppo. Versione 1.0 prevista per gennaio 2027, con congelamento delle funzionalità il 29 dicembre 2026.

**Già funzionante:**
- Finestra di gioco con titolo e sottotitolo
- Pianeta con alone, oceano e terre
- Luna con sfumature e crateri
- Campo di stelle casuali (alcune più luminose)
- Tre comete con code sfumate
- Anello orbitale attorno al pianeta

**In programma:**
- Razzo in orbita attorno al pianeta
- Ciclo di gioco con fisica (passo temporale fisso)
- Costruzione del razzo (BUILD), con stadi, serbatoi e moduli della capsula
- Atmosfera, calore e rientro
- Schermata di risultati e menu principale

Il documento di progettazione completo è in [PLAN.md](PLAN.md).

## Come aprire il progetto

Requisiti:
- Windows
- Visual Studio con il carico di lavoro "Sviluppo desktop con C++"
- Il file `immediate2d.h` nella cartella del progetto

Passi:
1. Apri `orbitaZero.slnx` con Visual Studio.
2. Verifica che il progetto sia impostato come applicazione Windows: **Proprietà → Linker → Sistema → Sottosistema → Windows**.
3. Premi **F5** (o il pulsante verde) per compilare ed eseguire.

## Controlli previsti

| Tasto | Azione |
|---|---|
| W / S | Acceleratore su / giù |
| Z / X | Acceleratore massimo / spegnimento motori |
| A / D | Ruota il razzo a sinistra / destra (1° per pressione) |
| Spazio | Stadio successivo / apri il paracadute |
| , / . | Accelerazione del tempo giù / su |
| M | Cambia vista (volo / mappa) |
| P | Pausa |
| Esc | Abbandona e torna ai risultati |

I controlli sono tutti a pressione singola, perché la libreria non rileva i tasti tenuti premuti.

## Struttura del progetto

- `OrbitaZero/` — codice sorgente del gioco
- `immediate2d.h` — libreria grafica usata dal progetto
- `PLAN.md` — progettazione, numeri e regole del gioco
- `orbitaZero.slnx` — soluzione di Visual Studio

## Autori

- Galtarossa Mattia
