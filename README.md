_This project has been created as part of the 42 curriculum by **pabartoc**._

## Description

**Philosophers** (`philo`) is a C implementation of the classic *Dining Philosophers* concurrency problem.  
The goal is to simulate philosophers sitting at a round table who alternate between eating, thinking, and sleeping without starving, using POSIX threads (`pthread`) and mutexes to prevent data races and deadlocks.

## Instructions

### Compilation

```bash
make
```

Available Makefile targets: `all`, `clean`, `fclean`, `re`.

### Execution

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Argument | Description |
| :--- | :--- |
| `number_of_philosophers` | Number of philosophers (and forks) at the table |
| `time_to_die` | Time (in ms) before a philosopher dies without starting a meal |
| `time_to_eat` | Time (in ms) it takes a philosopher to eat |
| `time_to_sleep` | Time (in ms) a philosopher spends sleeping |
| `number_of_times_each_philosopher_must_eat` | *(Optional)* Simulation stops once every philosopher has eaten at least this many times |

#### Example

```bash
./philo 5 800 200 200
```

## Resources

- [Mutex lock for Linux Thread Synchronization (src: geeksforgeeks)](https://www.geeksforgeeks.org/linux-unix/mutex-lock-for-linux-thread-synchronization/#google_vignette)

### AI Usage

AI tools were used as a learning assistant for explaining C concepts (e.g., stack vs. heap memory, compiler warnings)