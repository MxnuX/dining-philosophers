#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

/*
* MACROS
*/
#define NEEDED_FORK 3
#define PHILOSOPHER_COUNT 5
#define DX_FORKS 2
#define LX_FORKS 2
#define TOTAL_FORKS (PHILOSOPHER_COUNT * DX_FORKS)

/*
* STRUCT DECLARATIONS
*/
typedef enum State {
    EATING,
    THINKING
} State;

typedef struct Fork {
    int id;
    bool isFree;
    pthread_mutex_t mtx;
} Fork;

typedef struct Philosopher {
    int id;
    State state;
    Fork dxForks[DX_FORKS];
    pthread_t thread;
} Philosopher;

/*
* ARRAY DECLARATION
*/
Philosopher phils[PHILOSOPHER_COUNT];

/*
* THREADS FUNCTIONS DECLARATION
*/
char* print_state(int state) {
    return state ? "THINKING" : "EATING";
}

void* func(void* arg) {
    Philosopher *p = arg;
    int available_forks = 0;

    printf("Philosopher %d is %s...\n", p->id, print_state(p->state));
    
}

Fork* claim_forks(Philosopher* p, int* available_forks) {
    //
    Fork claimed_forks[NEEDED_FORK];
    int claimed_forks_count = 0;

    for(size_t i = 0; i < DX_FORKS; i++) {
        if(p->dxForks[i].isFree) {
            claimed_forks[i] = p->dxForks[i];

            pthread_mutex_lock(&p->dxForks[i].mtx);
            p->dxForks[i].isFree = false;
            pthread_mutex_unlock(&p->dxForks[i].mtx);
            
            claimed_forks_count++;
        }
    }

    Philosopher* left_philosopher = &phils[(p->id - 1) % PHILOSOPHER_COUNT];

    for(size_t i = 0; i < LX_FORKS; i++) {
        if(left_philosopher->dxForks[i].isFree) {
            claimed_forks[i] = left_philosopher->dxForks[i];

            pthread_mutex_lock(&left_philosopher->dxForks[i].mtx);
            left_philosopher->dxForks[i].isFree = false;
            pthread_mutex_unlock(&left_philosopher->dxForks[i].mtx);
            
            claimed_forks_count++;
        }
    }

    if(claimed_forks_count == 3) {
        return claimed_forks;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    /**
     * ARRAYS INITIALIZATION
     */
    for(size_t i = 0; i < PHILOSOPHER_COUNT; i++) {
        phils[i].id = i;
        phils[i].state = THINKING;
        
        for(size_t j = 0; j < DX_FORKS; j++) {
            phils[i].dxForks[j].id = j;
            phils[i].dxForks[j].isFree = true;
            
            pthread_mutex_init(&phils[i].dxForks[j].mtx, NULL);
        }
    }

    for(size_t i = 0; i < PHILOSOPHER_COUNT; i++) {
        pthread_create(&phils[i].thread, NULL, func, &phils[i]);
    }

    /**
     * WAIT FOR THREADS ENDING
     */
    for(size_t i = 0; i < PHILOSOPHER_COUNT; i++) {
        pthread_join(phils[i].thread, NULL);
    }

    return 0;
}