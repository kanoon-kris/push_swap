*This project has been created as part of the 42 curriculum by kboonkos, pmansak.*

# push_swap

## Description
`push_swap` is a program sorting a stack with 11 operations by using four strategies.

The metric being used is called disorder metric which quantifies how far an input stack is from being completely sorted in ascending order. To put it in simpler terms, imagine all possible pairs of distinct numbers in the stack. The order does matters, here. If there is any pairs whose bigger number precedes the lesser one, it will be counted as a `mistake`. Dividing all `mistake` with `total_pairs` will gain the the value of `disorder` used for adaptive strategy.

## Why `long` is not enough

Size depends on platforms:

| platform | `int` | `long` | `long long` |
| --- | --- | --- | --- |
| Linux x86-64 (42 Campus, LP64) | 4 | **8** | 8 |
| Windows x86-64 (LLP64) | 4 | **4** | 8 |

proof with real binary:

2147483647   → exit 0, no output
2147483648   → exit 1, "Error"
-2147483648  → exit 0
-2147483649  → exit 1, "Error"
99999999999999999999 → exit 1, "Error"   (20 digits not crashed)
+ / -        → exit 1, "Error"
1a           → exit 1, "Error"

### Simple: Selection Sort Adaptation (n²)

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

### Medium: Square Root Chunk Sort Adaptation (n√n)

Given n inputs, divide all inputs into roughly sqrt(n) chunks. Each chunk contains roughly sqrt(n) elements. After inputs are normalized, we get the scope of indices for each chunk. Start to process from chunk zeroth. Locate and push all elements of that chunk to stack b. Sort stack b. Repeat until all chunks are processed. Then push to stack a until stack b is empty.

### Complex: Radix Sort Adaptation (n log n)

This algorithm is adapted from the more generic algorithm called Bucket Sort. The constraint of this project render the number of possible buckets to only two. Binary number system is chosen as to represent two stack.

Firstly, the indices need to be normalized, meaning all all values, assuming valid integers, are assigned with new indices by how many numbers less than the number. For example, let A be an array consisting of {-1, 20, 400}. In this case, -1 is assigned as 0 because there is no numbers greater than it. 20 will be assigned as 1 as there is one number less than it. 400 is assigned as 2, accordingly. Secondly, bit-wise pass will be performed starting from the least significant digit (LSD). Since there are only two stacks we can use, binary numbers are chosen to represent them, adapting bucket sort to push_swap context. If the bit is zero, push it to b; otherwise, rotate a until all members are processed, then push b to a until b is empty. Redo the bit-wise pass again from least significant digit until the most significant digits.

### Adaptive Strategy

Calculate the disorder metric and decide which strategies to deploy based on the values. The threshold is as followed:

Let disorder be noted by D,

If D < 0.2, simple strategy is used.
If 0.2 <= D and D < 0.5, medium strategy is used.
If D >= 0.5, complex strategy is used.

## Instruction
### Compilation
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

Examples including strategy flags are as followed:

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

## Resources

### Articles & Documents

- Google search engine
- Linux man page

### AI Usage

## AI usage

I used an AI assistant, Claude (Anthropic), throughout this project. This section describes how.

**What the AI did**
- Explained concepts and answered questions when I asked. These included how to measure disorder as inversions over pairs and why the regime test can be done in integer arithmetic. They also covered the cost of selection, chunk and radix sorting, and why the complexity classes fit the subject's targets.
- Reviewed code I pasted and pointed out problems. It caught a misspelled function name in `is_flag`, header prototypes that did not match their definitions, an unused `argc` parameter, and `int` return types that should be `bool`. It also found places where memory could leak when an allocation fails midway through building the stack, and it flagged Norm violations.
- Suggested the approach of reading the flags first, then counting tokens, then filling a buffer, and supporting quoted lists such as `"3 2 1"`. 
- Wrote a test script and an allocation-failure harness that it ran in its own sandbox against builds of the code I shared. This covered invalid inputs, duplicates, flag combinations, operation counts, memory leaks and `malloc` failures. I also ran the script on my own machine. Some tests failed and I fixed the bugs they revealed. The script is a development aid and is not part of this repository.
- Analysed the benchmark numbers, including why a third-party tester that uses the classic thresholds reported failures. It also explained why very small inputs with high disorder get routed to the radix strategy in adaptive mode.
- Suggested possible improvements to the medium strategy: a larger chunk size and a rotate trick that reduces the cost of fetching elements back from stack B. I chose not to implement them, so the final code does not contain them.
- Helped with repository problems, such as a `libft` folder that was committed as a gitlink and made a fresh clone fail to build. It also advised on how to structure this README.

**What the AI did not do**
- It did not run anything on my machine. All results from my machine come from my own runs.
- It did not decide the project's design for me. I chose the thresholds, the strategies and when to stop optimizing.

I reviewed and tested the final code myself.

<!--
1. Refactor array workaround things. Parsing all flags and arguments in one round is better and easier from hearsay from 42 peers. It also makes the program to accept position-independent flags.
2. No need to store push_swap operations since it can be simultaneuously displayed
3. (long long) should be avoided making code defensive.
4. Rewrite the calculation logic for mistake and total_pairs.
	4.1 Use (double) instead of (long long).
	4.2 Simultaneously calculate mistakes while node adding travesal.
	4.3 No need to keep (total_pair) since it can be mathematically calculated by {n(n-1)/2}.
5. Edge case: Optimize the edge case for each algorithm regime, especially, the simple one. Does there exist correctness of passing even in edge case for all regime?
6. Try your best to keep the code best practice.
[x]7. Makefile: the flags (-MMD -MP) are only useful in case of multiple header files are present.
8. Do not re-type (string) by hands because human errors are real.
9. Utilize the look-up table to its fullest.
[0]10. Use (NULL) to indicate failures as much as possible.
//i tried on easy spot
11. Do not use this shit `return (func1(...), func2(...), ..., 0)`. It's inappropriate leaving evaluation vulnerable.
12. Failed live-coding.
[x]13. Unused functions. del peek, print_paylaod, get_value
//note ss rr rrr is deadcode too if no in subject -_-
14. Unmatched mathematical symbols for output of (--bench), specifically, (sqrt, italic character, exponent).
15. Unused 'value' attribute in payload.
-->
