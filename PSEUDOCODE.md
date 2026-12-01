CONSTANTS
    NUM_PHILOSOPHERS    = 5
    NEEDED_CHOPSTICKS   = 3
    TARGET_MEALS        = 3          (ROUTINE_ITERATIONS)

DATA
    Chopstick:
    
        mutex                        (the mutex IS the ownership)

    Philosopher:
        id
        state                        (THINKING | EATING)
        own_left_chopstick           (Chopstick, stored inside the philosopher)
        own_right_chopstick          (Chopstick, stored inside the philosopher)
        left_neighbor_chopstick      (pointer to left neighbor's own_right_chopstick)
        right_neighbor_chopstick     (pointer to right neighbor's own_left_chopstick)
        thread

    philosophers[NUM_PHILOSOPHERS]   (global array, so each struct already
                                      lives at its final address)

INIT_PHILOSOPHER(p, id)              (called on the array element in place)
    p.id    = id
    p.state = THINKING
    init mutex of own_left_chopstick
    init mutex of own_right_chopstick
    left_neighbor_chopstick  = NULL
    right_neighbor_chopstick = NULL

LINK_PHILOSOPHERS()                  (only stores pointers, no copies)
    for i in 0 .. NUM_PHILOSOPHERS-1
        philosophers[i].left_neighbor_chopstick  =
            &philosophers[(i - 1 + N) % N].own_right_chopstick
        philosophers[i].right_neighbor_chopstick =
            &philosophers[(i + 1) % N].own_left_chopstick

TRY_TO_EAT(p, meals_eaten)
    claimed = empty list
    candidates = [own_right, own_left, right_neighbor, left_neighbor]

    for each c in candidates
        if claimed.size < NEEDED_CHOPSTICKS
           and trylock(c.mutex) succeeds        (never blocks)
            claimed.add(c)

    if claimed.size == NEEDED_CHOPSTICKS
        p.state = EATING
        print "Philosopher <id> is EATING"
        sleep(4 seconds)
        p.state = THINKING
        meals_eaten++

    for each c in claimed                       (always release what we took)
        unlock(c.mutex)

ROUTINE(p)                                      (one thread per philosopher)
    meals_eaten = 0

    while meals_eaten < TARGET_MEALS
        think_time = random(0..9)
        sleep(think_time)
        print "Philosopher <id> was THINKING for <think_time> seconds"
        TRY_TO_EAT(p, meals_eaten)

    print "Philosopher <id> is done eating"

MAIN
    seed random generator with current time

    for each philosopher: INIT_PHILOSOPHER
    LINK_PHILOSOPHERS()

    for each philosopher: create thread running ROUTINE(philosopher)
    for each philosopher: join thread

    return success