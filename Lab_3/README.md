# Hash Hash Hash
This program compares the accuracy and the time it takes to generate three different hash table implementations: single-thread, single mutex multi-threaded, and multi-mutex multi-threaded.

## Building
To build the program, run the following command in the terminal. Make sure that you are in the directory containing all the files that are part of the program.
```shell
make
```

## Running
Once the program has to built, run the following command listed below to compare how the three different versions of hash tables compare:
```shell
./hash-table-tester -t [number_of_threads] -s [number_of_hash_table_entries_added_per_thread]
```
The default argument value for the `-t` flag is 4, while the default argument value for the `s` flag is 25,000. If you wish to run the program with the default value for either flag, you can omit that flag from the command you are about to run.

The following is an example output for the program:
```shell
./hash-table-tester -t 8 -s 50000
Generation: 86,426 usec
Hash table base: 1,338,682 usec
  - 0 missing
Hash table v1: 2,722,822 usec
  - 0 missing
Hash table v2: 276,695 usec
  - 0 missing
```

## First Implementation
In the `hash_table_v1_add_entry` function, I added the instructions to lock the mutex once at the start of the function and to unlock the mutex when the function is about to end (by either returning early or after executing the last line of code in the function). This means that only one thread can add an entry to the hash table at a time; so, I added the mutex in the `hash_table_v1` struct, which I initialize in `hash_table_v1_create` and destroy in `hash_table_v1_destroy` to prevent memory leaks.

The reason why we lock and unlock the mutex in `hash_table_v1_add_entry` is because there is a race condition that exists when two threads to attempt to add separate entries to the same index in the hash table within an overlapping time period. To ensure that this race condition never occurs, we designate the entire `hash_table_v1_add_entry` function as a critical section and block it off to ensure that only one thread is adding an entry to the hash table at any given time to ensure correctness.

### Performance
```shell
./hash-table-tester -t 8 -s 50000
Generation: 86,426 usec
Hash table base: 1,338,682 usec
  - 0 missing
Hash table v1: 2,722,822 usec
  - 0 missing
```
Version 1 is slower than the base version when running the program on a Linux server. As all other threads must wait for the thread currently holding the lock to release it before executing, it generates signficant overhead when executing the program.

## Second Implementation
In the `hash_table_v2_add_entry` function, I lock the entry's mutex right after obtaining the entry and unlock it before the `hash_table_v2_add_entry` function ends.

While the race condition in hash table v1 also exists in this version of hash table, we are instead allowed to use multiple mutexes in this implmentation. This leads to a modification of our implmentation in the hash table v1; we add a mutex in the `hash_table_entry` struct and intialize the mutex within every instance of `hash_table_entry` that is intialized in `hash_table_v2_create`. When the program finishes running, we destroy mutex within every instance of `hash_table_entry` that was intialized. This implmentation pretty much blocks the same critical section that is blocked in hash table v1 while maintaining the same correctness.


### Performance
```shell
./hash-table-tester -t 8 -s 50000
Generation: 86,426 usec
Hash table base: 1,338,682 usec
  - 0 missing
Hash table v1: 2,722,822 usec
  - 0 missing
Hash table v2: 276,695 usec
  - 0 missing
```
Version 2 is faster than both Version 1 and the base version when running this program on a Linux server. 

The reason why this version of the hash table runs much faster than the hash table v1 is because important criteria regarding the race condition: it occurs **only when two threads attempt to add separate entries to the same index in the hash table**. This means when two threads add separate entries to different indices in the hash table, this race condition does not occur. This means we are generating significant unnecessary overhead by blocking the critical section such that only one thread can add an entry to the hash table at a time. By using mutiple mutexes  such that we block the critical section so no two threads can add separate entries to same index in the hash table within an overlapping time period, we eliminate this unnecessary overhead while ensuring correctness during the program's operation.

## Cleaning up
To clean the program, run the following command in the terminal. Make sure that you are in the directory containing all the files that are part of the program.
```shell
make clean
```