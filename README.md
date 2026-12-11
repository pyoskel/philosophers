_This project has been created as part of the 42 curriculum by **pabartoc**._

## Description

**Philosophers** (`philo`) is a C implementation of Edsger Dijkstra's classic *Dining Philosophers* concurrency problem.

One or more philosophers sit at a round table with a large bowl of spaghetti in the center and as many forks as philosophers (one fork between each pair of neighbors). Each philosopher continuously cycles through three states:

1. **Eating** (requires holding both their left and right forks for `time_to_eat` ms)
2. **Sleeping** (releases both forks and sleeps for `time_to_sleep` ms)
3. **Thinking** (waits until both adjacent forks become available again)

The goal of the mandatory part is to simulate this lifecycle concurrently using **POSIX threads (`pthread`)** and **mutexes (`pthread_mutex_t`)** while strictly preventing **starvation**, **deadlocks**, **data races**, and **memory leaks**.

### Technical Highlights

- **Deadlock Prevention (Asymmetric Fork Order):** Even-numbered philosophers acquire their right fork first and left fork second, while odd-numbered philosophers acquire their left fork first and right fork second, breaking circular wait conditions.
- **Data-Race-Free Synchronization:** Shared mutable state (`stop_sim`, `last_meal_time`, `meals_eaten`) is protected by `data_lock`, and console output is serialized by `write_lock`. All nested locks strictly follow the global lock hierarchy (`forks` -> `write_lock` -> `data_lock`), preventing lock-order deadlocks and guaranteeing no log messages appear after a death.
- **Precise Timing (`precise_usleep`):** Instead of relying on a single long `usleep()` call (which can oversleep and ignore simulation termination), sleeping is broken into short `500 µs` intervals checked against `gettimeofday()` and the stop flag.
- **Dedicated Monitor Loop:** The main thread continuously monitors all philosophers at `1 ms` intervals to detect starvation within `< 10 ms` of actual death and to stop cleanly once every philosopher reaches the optional meal target.
- **Single-Philosopher Edge Case (`N = 1`):** Handled explicitly so the philosopher takes the single available fork, waits until `time_to_die`, and dies cleanly without blocking forever.

---

## Instructions

### Compilation

From inside the `philo/` directory, compile the project with:

```bash
make
```

The `Makefile` compiles with `cc -Wall -Wextra -Werror -pthread` and provides the following rules:

| Target | Action |
| :--- | :--- |
| `make` / `make all` | Builds the `philo` executable |
| `make clean` | Removes compiled object files (`src/*.o`) |
| `make fclean` | Removes object files and the `philo` executable |
| `make re` | Performs a full rebuild (`fclean` followed by `all`) |

---

### Usage & Execution

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

#### Arguments

All arguments must be **strictly positive integers** (`1` to `INT_MAX`). Invalid inputs (negative values, `0`, non-numeric characters, integer overflows, or wrong argument counts) print an error message to `stderr` and exit with status `1`.

| Argument | Required | Unit | Description |
| :--- | :---: | :---: | :--- |
| `number_of_philosophers` | Yes | count | Number of philosophers sitting at the table (and total number of forks) |
| `time_to_die` | Yes | ms | Maximum time a philosopher can go without **starting** a meal before dying |
| `time_to_eat` | Yes | ms | Duration a philosopher spends eating while holding two forks |
| `time_to_sleep` | Yes | ms | Duration a philosopher spends sleeping after putting both forks down |
| `number_of_times_each_philosopher_must_eat` | No | count | If provided, the simulation stops cleanly once every philosopher has completed at least this many meals. If omitted, the simulation runs until a philosopher dies. |

#### Output Log Format

Every state change is logged to `stdout` without overlapping messages:

```text
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died
```

- `timestamp_in_ms`: Elapsed time in milliseconds since the simulation started (`0` at launch).
- `X`: Philosopher ID (`1` to `number_of_philosophers`).

#### Usage Examples & Expected Behavior

```bash
# 1. Single philosopher edge case: cannot pick up a second fork -> dies at ~800 ms
./philo 1 800 200 200

# 2. Normal infinite run: no philosopher should die (stop with Ctrl+C)
./philo 5 800 200 200

# 3. Finite run with meal target: stops automatically after each philosopher eats 7 times
./philo 5 800 200 200 7

# 4. Tight timing survival test: no philosopher should die (stop with Ctrl+C)
./philo 4 410 200 200

# 5. Starvation test: a philosopher must die around ~310 ms (within 10 ms) with no logs afterward
./philo 4 310 200 100

# 6. Invalid input examples (prints error to stderr and exits with code 1)
./philo -5 800 200 200
./philo 5 800 200
./philo 0 800 200 200
```

---

### Testing & Verification

#### Data Races (ThreadSanitizer — macOS & Linux)

Temporarily compile with `-fsanitize=thread` (without modifying the `Makefile`), run tests, then rebuild normally:

```bash
make fclean && make CFLAGS="-Wall -Wextra -Werror -pthread -g -fsanitize=thread"
./philo 5 800 200 200 5
./philo 4 310 200 100
make fclean && make
```

#### Memory Leaks (macOS)

```bash
leaks --atExit -- ./philo 5 800 200 200 3
```

#### Memory Leaks & Concurrency Checks (Ubuntu / Linux)

Make sure the binary is compiled **without** `-fsanitize=thread` before running Valgrind tools:

```bash
# Memory leak check
valgrind --leak-check=full --show-leak-kinds=all ./philo 5 800 200 200 3

# Data race & lock-order deadlock check
valgrind --tool=helgrind ./philo 5 800 200 200 3

# Alternative thread error detector
valgrind --tool=drd ./philo 5 800 200 200 3
```

---

### Project Structure

```text
philo/
├── Makefile          # Build configuration (-Wall -Wextra -Werror -pthread)
├── inc/
│   └── philo.h       # Struct definitions (t_table, t_philo), includes & prototypes
└── src/
    ├── main.c        # Entry point, thread creation & joining, simulation lifecycle
    ├── parsing.c     # Input validation and overflow-safe argument parsing
    ├── init.c        # Dynamic allocation, mutex initialization, philosopher setup & cleanup
    ├── routine.c     # Philosopher lifecycle (fork locking, eating, sleeping, thinking, N=1)
    ├── monitor.c     # Starvation & meal-count monitoring loop
    └── utils.c       # Overflow-safe atol, error printing, millisecond clock & precise_usleep
```

---

## Resources

- [Dining Philosophers Problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Mutex Lock for Linux Thread Synchronization — GeeksforGeeks](https://www.geeksforgeeks.org/linux-unix/mutex-lock-for-linux-thread-synchronization/)
- POSIX Manual Pages: `man pthread_create`, `man pthread_join`, `man pthread_mutex_init`, `man pthread_mutex_lock`, `man gettimeofday`, `man usleep`

### AI Usage

AI tools were used as a mentoring and learning assistant during this project for the following tasks:

- **Conceptual Explanations:** Understanding multithreading fundamentals, stack vs. heap memory allocation, mutexes, deadlocks, data races, lock-ordering hierarchies, and `gettimeofday` / `struct timeval` arithmetic.
- **Testing & Documentation:** Selecting verification commands (`-fsanitize=thread`, `leaks`, `valgrind`/`helgrind`) and structuring the usage and documentation sections of this `README.md`.
