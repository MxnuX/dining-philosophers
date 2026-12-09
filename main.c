#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define NEEDED_CHOPSTICKS 3
#define TOTAL_PHILOSPHERS 5
#define TOTAL_CHOPSTICKS (TOTAL_PHILOSPHERS * 2)
#define ROUTINE_ITERATIONS 3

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
    return idx ? "EATING" : "THINKING";
}

int init_chopstick(Chopstick* c) {
    pthread_mutex_init(&c->mtx, NULL);
    c->in_use = false;

    return SUCCESS;
}

int init_philosopher(Philosopher *p, int id) {
    p->id = id;
    init_chopstick(&p->left_chopstick);
    init_chopstick(&p->right_chopstick);
    p->left_phils_chopstick = NULL;
    p->right_phils_chopstick = NULL;
    p->available_forks = 0;
    p->state = THINKING;
    return SUCCESS;
}

void link_philosophers() {
    for(int i = 0; i < TOTAL_PHILOSPHERS; i++) { 
        philosophers_array[i].left_phils_chopstick = &philosophers_array[(i + TOTAL_PHILOSPHERS - 1) % TOTAL_PHILOSPHERS].right_chopstick; 
        philosophers_array[i].right_phils_chopstick = &philosophers_array[(i + 1) % TOTAL_PHILOSPHERS].left_chopstick;
    }
}

void eating(Philosopher *p, int* eating_counter) {
    Chopstick* claimed_chopsticks[NEEDED_CHOPSTICKS] = {NULL, NULL, NULL};
    Chopstick* reachable_chopsticks[4] = {
        &p->left_chopstick,
        &p->right_chopstick, 
        p->left_phils_chopstick, 
        p->right_phils_chopstick
    };

    int idx = 0;

    for(size_t i = 0; i < 4; i++) {
        if(p->available_forks < 3 && !pthread_mutex_trylock(&reachable_chopsticks[i]->mtx)) {
            claimed_chopsticks[idx] = reachable_chopsticks[i];
            p->available_forks++;
            idx++;
        }
    }

    /*
    if(p->available_forks < 3 && !pthread_mutex_trylock(&p->right_chopstick.mtx)) {
        claimed_chopsticks[idx] = &p->right_chopstick;
        p->available_forks++;
        idx++;
    }

    if(p->available_forks < 3 && !pthread_mutex_trylock(&p->left_chopstick.mtx)) {
        claimed_chopsticks[idx] = &p->left_chopstick;
        p->available_forks++;
        idx++;
    }

    if(p->available_forks < 3 && !pthread_mutex_trylock(&p->right_phils_chopstick->mtx)) {
        claimed_chopsticks[idx] = p->right_phils_chopstick;
        p->available_forks++;
        idx++;
    }

    if(p->available_forks < 3 && !pthread_mutex_trylock(&p->left_phils_chopstick->mtx)) {
        claimed_chopsticks[idx] = p->left_phils_chopstick;
        p->available_forks++;
        idx++;
    }
    */

    if(p->available_forks == NEEDED_CHOPSTICKS) {
        p->state = EATING;
        printf("----- Philospher %d is %s -----\n", p->id, translate_enum(p->state));
        sleep(4);
        p->state = THINKING;
        (*eating_counter)++;
    }

    for(size_t i = 0; i < idx; i++) {
        pthread_mutex_unlock(&claimed_chopsticks[i]->mtx);
        p->available_forks = 0;
    }
}

void* routine(void* arg) {
    Philosopher* p = arg;

    int eating_counter = 0;

    while(eating_counter < ROUTINE_ITERATIONS) {
        int random = rand() % 10;

        sleep(random);
        printf("Philosopher %d was %s for %d seconds.\n", p->id, translate_enum(p->state), random);

        eating(p, &eating_counter);
    }

    printf("///////Philosopher %d is done eating.\n", p->id);


    return NULL;
}

int main() {
    srand(time(NULL));

    for(size_t i = 0; i < TOTAL_PHILOSPHERS; i++) {
        init_philosopher(&philosophers_array[i], (int)i);
    }

    link_philosophers();

    for(size_t i = 0; i < TOTAL_PHILOSPHERS; i++) {
        pthread_create(&philosophers_array[i].thread, NULL, routine, &philosophers_array[i]);
    }

    for(size_t i = 0; i < TOTAL_PHILOSPHERS; i++) {
        pthread_join(philosophers_array[i].thread, NULL);
    }

    return SUCCESS;
}