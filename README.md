*This project has been created as part of the 42 curriculum by kboonkos, pmansak.

# push_swap

## Description [wip]
`push_swap` is a program sorting a stack with 11 operations by using four strategies.

The metric being used is called disorder metric which quantifies how far an input stack is from being completely sorted in ascending order. To put it in simpler terms, imagine all possible pairs of distinct numbers in the stack. The order does matters, here. If there is any pairs whose bigger number precedes the lesser one, it will be counted as a `mistake`. Dividing all `mistake` with `total_pairs` will gain the the value of `disorder` used for adaptive strategy.

### Simple: Selection Sort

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

### Medium: Chunk Sort [wip]

### Complex: Radix Sort [wip]

### Adaptive Strategy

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

Invalid inputs include:
- non-integer values,
- duplicated integers,
- repeated or conflicting strategy flags,
- flags after integers,
- empty quoted argument,
- other separators than space.

Given the invalid input, `Error` will be displayed.

Given no inputs, the executable will return the command prompt.

## Resources [wip]

### Articles & Documents

- Google search engine
- Linux man page

### AI Usage [wip]

## Technical Choices [wip]
