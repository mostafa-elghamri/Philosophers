# philosophers

*This project has been created as part of the 42 curriculum by moelgham.*

## Description

This project is about the classic dining philosophers problem, but written with threads instead of processes. A number of philosophers sit around a round table with a bowl of spaghetti in the middle. Between each pair of philosophers there is one fork, and a philosopher needs two forks to eat. They alternate between eating, sleeping, and thinking, and the simulation must stop when someone dies of starvation. The goal is to keep everyone alive while respecting the shared forks.

I wrote this project alone. The main challenge was not the algorithm but the timing and the locking. Threads run at unpredictable speeds, so the code has to be careful about when a fork is locked, when the state is printed, and when the simulation stops. A single misplaced mutex unlock, or a single unprotected read, can make the program print overlapping messages or report a death that did not actually happen.

The implementation has four main parts: parsing and validation, the philosopher routine, the supervisor that watches for deaths, and the time and mutex utilities.

## Instructions

### Compilation

```bash
make
```

This builds the `philo` executable. The Makefile supports all, clean, fclean, and re, and compiles with the usual 42 flags.

### Execution

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

All time values are in milliseconds. The last argument is optional, and if it is given, the simulation stops when all philosophers have eaten at least that many times.

Examples:

```bash
./philo 5 800 200 200
./philo 5 800 200 200 7
./philo 1 800 200 200
```

The output is one line per action, in this format:

```
timestamp_in_ms philosopher_id message
```

For example:

```
0 1 is thinking
1 1 has taken left fork
2 1 has taken right fork
3 1 is eating
203 1 is sleeping
403 1 is thinking
```

### Error cases

The program prints an error to standard error and exits with status 1 in these cases:

- Wrong number of arguments (less than 4 or more than 5).
- Any argument that is not a positive integer, or that overflows an int.
- Any argument equal to zero or negative.

For example:

```
$> ./philo 5 800 200
Error: Too few arguments!
$> ./philo 5 800 200 abc
abc: invalid argument
```

## How it works

The program is built around a shared data structure, one thread per philosopher, and one mutex per fork, plus a few extra mutexes for printing and for stopping the simulation.

### Data structures

There are three structures that matter.

The `t_data` structure holds the shared state: the number of philosophers, the three time values, the optional must-eat count, the number of philosophers who have already completed their meals, the start time, and the three mutexes (one for printing, one for the total meal counter, one for the simulation stop flag). It also holds the array of forks.

The `t_philo` structure holds per-philosopher state: their id, how many times they have eaten, the time of their last meal, their thread, a pointer to the shared data, and a small mutex to protect the last-meal timestamp.

The `t_resources` structure is just a container for the arrays of philosophers and forks, so the main function can allocate them on the stack without using global variables. The subject forbids global variables, so this is the standard way around that.

### Parsing and setup

`validate_input` checks each argument: it must contain only digits (no negative sign, no decimal point, no spaces), and the value after conversion must be strictly positive and fit in an int. I also call `ft_atoi` myself instead of the libc one, because the libc version silently accepts trailing garbage and I want to reject things like `123abc`.

`set_data` initializes the data structure and the resources. All mutexes are created here, including the per-philosopher mutex for the last-meal timestamp, which I added because the supervisor reads that field from a different thread than the one that writes it.

### The philosopher routine

Each philosopher runs `routine`, which first checks a special case: if there is only one philosopher, they take the left fork and then sleep forever, because they can never acquire a second fork. The subject expects this behavior and most testers check it.

The routine then runs the main loop. On each iteration the philosopher eats, sleeps, and thinks. The eat function takes the two forks (in a specific order depending on the philosopher's id parity), records the time of the meal, sleeps for the duration of a meal, and releases the forks.

The odd/even split is what prevents the classic deadlock. If every philosopher tried to grab the left fork first, they would all hold one fork and wait for the next, and nobody would eat. By alternating the order, half of them go right-then-left and the other half left-then-right, which breaks the cycle.

The sleep and think steps are just calls to my own `my_usleep`, with a small extra delay if the philosopher's id is odd, to distribute the load more evenly. There is also an extra delay when `time_to_eat` is longer than `time_to_sleep`, which keeps philosophers from grabbing forks too eagerly and starving their neighbors.

### The supervisor

The supervisor runs in the main thread after all philosophers have been created. It loops forever and checks two things: whether any philosopher has died, and whether all philosophers have completed their required meals.

A philosopher is considered dead if the current time minus their last meal is greater than `time_to_die`. The check is done on each philosopher under their per-philosopher mutex, so it is safe against the routine updating the timestamp at the same time.

When a death is detected, the supervisor sets the simulation stop flag, prints the death message, and returns. The philosopher threads check that flag at the start of every loop iteration and exit when it is set.

When the must-eat count is given and all philosophers have reached it, the supervisor sets the stop flag and returns without printing a death. This is the normal termination.

The loop in the supervisor has a tiny `usleep(100)` at the bottom to avoid burning CPU, which is small enough not to affect the timing precision the subject asks for.

### Time handling

`get_current_time` uses `gettimeofday` and returns the number of milliseconds since a given start time. The main call passes the simulation start time, so all timestamps in the output are relative to the start of the simulation.

`my_usleep` is my own version of `usleep`, with one important difference: it checks the stop flag every half millisecond, so a philosopher who is sleeping can exit quickly when the simulation stops. The libc `usleep` would just sleep through the flag and delay the program's exit.

## What I learned

The hardest part of this project was not the code itself, it was getting the timing right. My first version printed overlapping messages, my second version declared deaths that had not happened, and my third version deadlocked with two philosophers. Each one taught me something specific.

The overlapping messages came from not protecting the print with the stop-flag check. I fixed it by locking the print mutex, then locking the stop mutex, checking the flag, and only printing if it was not set. This means a death message can never be printed after the simulation has already stopped, which is exactly what the subject requires.

The false deaths came from reading the last-meal timestamp without a mutex. The compiler and the CPU can reorder reads and writes across threads, so the supervisor was occasionally seeing a stale value and declaring the philosopher dead. Adding the per-philosopher mutex fixed it.

The deadlock came from the classic left-then-right ordering. Switching to the odd/even split fixed it without any other change.

Beyond the specific bugs, the project taught me to think in terms of synchronization primitives rather than in terms of code that "just runs". Every shared piece of state has to be considered: who writes it, who reads it, and in what order. The mutexes in this project are not decoration, they are the structure that makes the program correct.

## Resources

The 42 philosophers subject. The POSIX threads documentation, especially the man pages for pthread_create, pthread_join, pthread_mutex_init, pthread_mutex_lock and pthread_mutex_unlock. The man page for gettimeofday, which I used for the timestamp. A few blog posts about the dining philosophers problem and about the correct way to prevent deadlock with the odd/even fork ordering. And conversations with peers at 42 about how to avoid false death reports and how to make the supervisor efficient without busy-waiting too hard.

### How AI was used

I used AI as a learning and debugging tool, not as a code generator. Every line in this project was written, tested, and can be explained by me.

I used it mainly for two things. First, to understand the timing requirements of the subject more precisely, especially the rule about death messages appearing within 10 milliseconds of the actual death. I asked for explanations of how the rule is tested in practice, then verified each answer by writing small test programs and running them against the timer.

Second, to debug the synchronization bugs I described above. When the program printed overlapping messages or false deaths, I described the symptom to the AI, got possible causes, and tested each hypothesis in a minimal reproduction before touching the main code. This discipline saved me a lot of hours, and it also made me better at isolating synchronization problems.

I did not use AI to write functions, and I did not commit any code I could not explain line by line. The structure of the program, the choice of mutexes, the odd/even fork ordering, and the supervisor design are all decisions I made myself and can defend during the evaluation.
