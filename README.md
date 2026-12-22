*This activity has been created as part of the 42 curriculum by mklegeri, arimamov.*

# Push_swap

## Description

`push_swap` is a sorting program which receives a list of integers,
sorts it by using only two stacks and the available operations to move or 
rearrange elements with:
 `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`.

This implementation includes four sorting strategies:

- **Simple** - `O(n^2)`           bubble-sort;
- **Medium** - `O(n * sqrt(n))`   chunk-sort;
- **Complex** - `O(n log n)`      radix-sort;
- **Adaptive** -                  default strategy, which measures disorder and chooses one
                                  of the three algorithms above.

## Instructions

### Build

build from scratch:

```bash
make
```

```bash
make clean
make fclean
```

rebuild everything from scratch:

```bash
make re
```

### Run

```bash
./push_swap 2 1 3 6 5 8
```

With no arguments, the program exits without printing anything.

### Strategy selection

```bash
./push_swap --adaptive 4 67 3 87 53 4
./push_swap --simple 5 4 3 2 1
./push_swap --medium 5 4 3 2 1
./push_swap --complex 4 67 3 87 23
```
The strategy flags can be combined with `--bench`.
`--bench` sends statistics to standard error and keeps the operation stream on
standard output:

```bash
./push_swap --bench --adaptive 4 67 3 87 23
```

benchmark:

- disorder of the initial stack;
- the strategy and its theoretical complexity;
- the total operation count;
- a count for every Push_swap operation.

## Contributors

- **mklegeri** - shared development, simp, medium, compl, handlers, benchmark
- **arimamov** - shared development, simp, compl, benchmark

## Resources

- [Radix sort](https://www.youtube.com/watch?v=XiuSW_mEn7g)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Insertion and bubble sort](https://en.wikipedia.org/wiki/Sorting_algorithm)

### AI use

AI was used as a development assistant to help with sorting algorithms, explain edge cases, 
check the build and commands, test the output.