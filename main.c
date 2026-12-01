#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define NEEDED_CHOPSTICKS 3
#define TOTAL_PHILOSPHERS 5
#define TOTAL_CHOPSTICKS 10

#define ERROR 1
#define SUCCESS 0

typedef enum State {
    THINKING,
    EATING
} State;

typedef struct Chopstick {
    pthread_mutex_t mtx;
    bool in_use;
} Chopstick;

typedef struct Philosopher {
    Chopstick left_chopstick;
    Chopstick right_chopstick;
    Chopstick *left_phils_chopstick;
    Chopstick *right_phils_chopstick;
    pthread_t thread;
    State state;
    int id;
    int available_forks;
} Philosopher;

Philosopher philosophers_array[TOTAL_PHILOSPHERS];

char* translate_enum(int idx) {
    return idx? "EATING" : "THINKING";
}

// Da verificare, la prima soluzione che avevo in mente previene i comportamenti indefiniti sulle copie di mutex
Chopstick init_chopstick() {
    Chopstick c;

    pthread_mutex_init(&c.mtx, NULL);
    c.in_use = false;

    return c;
}

Philosopher init_philosopher(int id) {
    Philosopher p;

    p.id = id;
    p.left_chopstick = init_chopstick();
    p.right_chopstick = init_chopstick();
    p.left_phils_chopstick = NULL;
    p.right_phils_chopstick = NULL;
    p.available_forks = 0;

    return p;
}

void link_philosophers() {
    for(int i = 0; i < TOTAL_PHILOSPHERS; i++) { 
        philosophers_array[i].left_phils_chopstick = &philosophers_array[(i + TOTAL_PHILOSPHERS - 1) % TOTAL_PHILOSPHERS].right_chopstick; // A quanto pare il modulo tra num negativi ha un comportamento diverso... questa soluzione previene l'errore
        philosophers_array[i].right_phils_chopstick = &philosophers_array[(i + 1) % TOTAL_PHILOSPHERS].left_chopstick;
    }
}

void* routine(void* arg) {
    Philosopher* p = arg;
}



int main() {

    for(size_t i = 0; i < TOTAL_PHILOSPHERS; i++) {
        philosophers_array[i] = init_philosopher(i);
    }

    link_philosophers();

    return 0;
}