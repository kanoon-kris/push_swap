*This project has been created as part of the 42 curriculum by kboonkos, pmansak.

# push_swap

## Description [wip]
`push_swap` is a program sorting a stack with 11 operations by using four strategies.

The metric being used is called disorder metric which quantifies how far an input stack is from being completely sorted in ascending order. To put it in simpler terms, imagine all possible pairs of distinct numbers in the stack. The order does matters, here. If there is any pairs whose bigger number precedes the lesser one, it will be counted as a `mistake`. Dividing all `mistake` with `total_pairs` will gain the the value of `disorder` used for adaptive strategy.

### Simple: Selection Sort Adaptation (n^2)

In this project, selection sort with special case of three elements are selected.
The overview is as followed:

Assuming inputs are valid integers, if there are three or more integers, the classic insertion sort is used and all sorted numbers will be pushed to stack b until there are 3 integers remained, then a specific strategy for sorting exactly three numbers will be used.

The detailed explanation is as followed:

1. Locate the smallest number in stack a.
2. Bring the smallest number in stack a to top of it.
3. Push the smallest number in stack at the top to stack b.
4. Repeat 1. to 3. until there are three numbers.
5. Use specific and hard-coded algorithm to efficiently sort exactly the remaining three numbers.
6. Push all numbers from stack b back to stack a until stack b is empty.

### Medium: Square Root Chunk Sort Adaptation (n sqrt (n)) [wip]

### Complex: Radix Sort Adaptation (n log n) [wip]

This algorithm is adapted from the more generic algorithm called Bucket Sort. The constraint of this project render the number of possible buckets to onl two. Binary number system is chosen as to represent two stack.

Firstly, the indices need to be normalized, meaning all all values, assuming valid integers, are assigned with new indices by how many numbers less than the number. For example, let A be an array consisting of {-1, 20, 400}. In this case, -1 is assigned as 0 because there is no numbers greater than it. 20 will be assigned as 1 as there is one number less than it. 400 is assigned as 2, accordingly. Secondly, biwise pass will be performed starting from the least significant digit (LSD). Since there are only two stacks we can use, binary numbers are chosen to represent them, adapting bucket sort to push_swap context. If the bit is zero, push it to b; otherwise, rotate a until all members are processed, then push b to a until b is empty. Redo the bitwise pass again from least significat digit until the most signigicat digits.

### Adaptive Strategy [wip]

## Instruction
### Compilaiton
Clone this project and `make` to build the executable.

 - `make clean` to remove object files (`.o`) and dependency files (`.d`).

- `make fclean` to remove both object files, dependency files,  and the executable.
 
- `make re` to remove both object files, dependency files, and the executable, then re-build it again.

### Execution
Run  
```
./push_swap [--bench] [--simple | --medium | --complex | --adaptive] INTEGER...
```  
to display `push_swap` operations sorting the sequence to `stdout`.

Example:

`./push_swap 42 67 711`

`./push_swap "42 67 711"`

`./push_swap --bench --simple 42 67 711`

There are five optional flags: a benchmark flag and other four strategy flags.

The followings are description and outputs of benchmark flag:

 - `--bench` to display benchmark with disorder metric, and frequency of operations to `stderr`. See below,
```
[bench] disorder:  49.75%
[bench] strategy:  Adaptive / O(n sqrt(n))
[bench] total_ops:  7963
[bench] sa:  0  sb:  0  ss:  0  pa:  500  pb:  500
[bench] ra:  4983  rb:  1008  rr:  0  rra:  0  rrb:  972  rrr:  0
```
The followings are available strategy flags:
 - `--simple` to force the program to deploy selection sort (n^2)
 - `--medium` to force the program to deploy chunk sort (n sqrt(n))
 - `--complex` to force the program to deploy radix sort (n log(n))
 - `--adaptive` to force the program to select strategy flags based on measured disorder metrics of the initial integer sequence. This is the default if no strategy flags are given.

Examples including strateg flags are as followed:

```
./push_swap --simple 9 8 7 6 5 4 3 2 1 0
./push_swap --medium 9 8 7 6 5 4 3 2 1 0
./push_swap --complex 9 8 7 6 5 4 3 2 1 0
./push_swap --adaptive 9 8 7 6 5 4 3 2 1 0
```

Invalid inputs include:
- non-integer values,
- duplicated integers,
- repeated or conflicting strategy flags,
- flags after integers,
- empty quoted argument,
- other separators than space.

Given the invalid input, `Error` will be displayed.

Given no inputs, the executable will return the command prompt.

**TIP**  
To count operations, you could do this:
```
ARG="9 8 7 5 4 3 2 1 0"; ./push_swap --complex $ARG | ./checker_linux $ARG
```

## Resources [wip]

### Articles & Documents

- Google search engine
- Linux man page

### AI Usage [wip]

## Technical Choices [wip]
