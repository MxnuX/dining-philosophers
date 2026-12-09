# Dining Philophers Problem [Progetto Esame]

## Indice

1. [Descrizione Problema](#1-descrizione-problema)
2. [Soluzione Sviluppata](#2-soluzione-sviluppata)
3. [Come viene gestita la concorrenza](#3-come-viene-gestita-la-concorrenza)

## 1. Descrizione Problema
Dining Philophers è il classico problema di sincronizzazione e concorrenza in informatica. La soluzione sviluppata in questo progetto è una variante più complessa di tale problema.

Nel problema originale vi erano 5 filosofi, contando 1 singola bacchetta tra di essi; e per poter mangiare il filosofo aveva bisogno di 2 forchette.

In questa variante vi sono 5 filosofi e due bacchette tra ognuno di loro, aumentando la complessità dei controlli da eseguire per le condizioni per il cambio di stato. Infatti le bacchette necessarie per permettere la condizione di **mangiare**, sono quelle di bloccare 3 bacchette e non più due.

## 2. Soluzione sviluppata
In questa sezione vengono coperti i dettagli implementativi che abbiamo deciso di sviluppare.

### Macro
```c
#define NEEDED_CHOPSTICKS 3     /* Bacchette necessarie per mangiare
```

```c
#define TOTAL_PHILOSPHERS 5     /* Quanti filosofi ci sono nel problema
```

```c
#define TOTAL_CHOPSTICKS (TOTAL_PHILOSPHERS * 2)    /* Quante bacchette ci sono in totale
```

```c
#define ROUTINE_ITERATIONS 3    /* Quante volte un filosofo può mangiare prima di essere sazio e concludere la routine
```

---

### Strutture
```mermaid
classDiagram
direction TB
    class State {
        THINKING
        EATING
    }

    class Philopher {
        Chopstick left_chopstick
        Chopstick right_chopstick
        Chopstick *left_phils_chopstick
        Chopstick *right_phils_chopstick
        pthread_t thread
        State state
        int id
        int available_forks
    }

    class Chopstick {
	    pthread_mutex_t mtx
    }

	<<enum>> State
	<<struct>> Philopher
	<<struct>> Chopstick
```

L'enum **State** serve per tenere traccia dello stato del filosofo, ovvero lo stato in cui sta **mangiando** oppure **pensando**.

La struct **Chopstick** rappresenta le bacchette e come unico campo interno hanno il mutex (ha lo scopo di permette la mutua esclusione).

La struct **Philopher** invece rappresenta ogni singolo filosofo all'interno del progetto. Tra quelle create, è la struct più grande e complessa infatti rispetto alle altre detiene più campi all'interno come:
- Chopstick left_chopstick --> la forchetta subito a sinistra del filosofo;
- Chopstick right_chopstick --> la forchetta subito a destra del filosofo;
- Chopstick *left_phils_chopstick --> la forchetta destra del filosofo alla sua sinistra (collegato come puntatore così da facilitare accesso);
- Chopstick *right_phils_chopstick --> la forchetta sinistra del filosofo alla sua destra (collegato come puntatore così da facilitare accesso);
- pthread_t thread --> ogni filosofo ha un thread che verrà creato e fatto partire una volta che ogni campo della struct sarà stato dichiarato;
- State state --> stato del filosofo
- int id --> id filosofo;
- int available_forks --> quante forchette disponibili ha all'inizio per poter mangiare (parte da zero così obbligato a fare il controllo);

---

### Funzioni
Le funzioni principali utilizzate in questo progetto sono le seguenti:

```c
char* translate_enum(int idx)   /* Serve per tradurre correttamente l'indice della ENUM; utilizzata in fase di stampa.
```

```c
int init_chopstick(Chopstick* c)    /* Vengono inizializzate le bacchette passate come valore
```

```c
int init_philosopher(Philosopher *p, int id)    /* Vengono inizializzati i fisolofi passate come valore
```

```c
void link_philosophers()    /* Funzione che collega i puntatori della struct filosofi con le corrette bacchette
```

```c
void eating(Philosopher *p, int* eating_counter)    /* Funzione che controlla la disponibilità delle forchette e se viene verificata la condizioni, i filosofi mangiano
```

```c
void* routine(void* arg)    /* Routine, ovvero funzione che esegue il thread
```

---

## 3. Come viene gestita la concorrenza
1. Ogni filosofo all'inizio della propria routine si mette a pensare per un tempo randomico tra i 10 secondi.
2. Entrano dentro la funzione **eating** ed effettuano i controlli su un'array che contiene le bacchette raggiungibi e ne verifica la possibilità di poterle bloccare.
3. Appena riesce a bloccare 3 bacchette mangia per 4 secondi per poi rilasciarle. Se invece non riesce a bloccare 3 bacchette, non mangia e sblocca le bacchette che aveva bloccato.
4. Il filosofo ripete queste azioni per un totale di 3 volte prima di essere sazio e di concludere la propria routine.