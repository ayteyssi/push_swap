*This project has been created as part of the 42 curriculum by yghergho and ayteyssi*.

# push_swap
![School](https://img.shields.io/badge/School-42-black)
![Language](https://img.shields.io/badge/Language-C-blue)

A stack-based sorting algorithm project with limited operational constraints.


## 📝 Description

**Push_swap** is a project that challenges us to sort data on a stack (`Stack A`), with a limited set of instructions, using the fewest number of moves possible.

The core of the project lies in algorithmic complexity. Unlike standard sorting algorithms that have direct access to array elements, we must sort data by manipulating only the top elements of two stacks (`Stack A` and `Stack B`).

The goal is to understand how to implement some of the most used sorting algorithms, to the `push_swap`'s logic and restrictions.

### Key Features (Flag system):
The subject requires to implement a "flag system" that changes the behavior of how `push_swap` works.

- `--bench`: Displays detailed statistics (move count, operation types, disorder percentage) on `stderr`.

- `--easy`, `--medium`, `--complex`: Forces a specific sorting mode.

- `--adaptive`: Lets the program decide the best strategy (default).

A robust parsing handles input errors strictly (duplicates, non-numeric inputs, `INT_MAX`/`INT_MIN` overflows, flag conflicts).

### Allowed Operations
Sorting is performed using only the following instructions:

Command | Action | Description
:--- | :--- | :--- |
`sa`, `sb`, `ss` | Swap | Swaps the first 2 elements at the top of a stack.
`pa`, `pb` | Push | Takes the first element of one stack and puts it at the top of the other.
`ra`, `rb`, `rr` | Rotate | Shifts all elements up by 1. The first element becomes the last one.
`rra`, `rrb`, `rrr` | Reverse Rotate | Shifts all elements down by 1. The last element becomes the first one.

### Benchmark & Analysis

Thanks to the `--bench` flag, you can visualize the algorithm's performance:

```bash
$> ./push_swap --bench 5 1 4 2 8
```

**Output (stderr):**
```
disorder: 0.60
strategy: Simple (O(n^2))
total_ops: 8
sa: 1 sb: 0 ss: 0 pa: 2 pb: 2 ...
```
---

## 🔧 Instructions

### Compilation

To compile the project, simply run the `make` command at the root of the project's directory:

```bash
$> make
```

This will generate the `push_swap` executable.

Note: You can use `make clean` to remove object files, `make fclean` to remove the executable, or `make re` to recompile everything.

### Running the Program

The basic usage takes a list of integers as arguments. The program will output the list of instructions required to sort the stack.

```bash
$> ./push_swap 2 1 3 6 5 8
```

### Using Flags
You can combine flags with the number list. Since the parsing system handles flags independently, they can be placed before the numbers.

**Example with Benchmark:**

```bash
$> ./push_swap --bench 5 2 9 1 3
```
**Example forcing a specific complexity strategy:**

```bash
./push_swap --complex --bench 10 20 5 4 1
```

---

Random Number Generation
To test with a large set of random numbers, you can use the shuf command to generate arguments:

```bash
$> ARG=$(shuf -i 0-100 -n 100); ./push_swap --bench $ARG
```

**WARNING** : The command above needs to be run in a **bash** terminal. This will **not work** using **zsh**, because the numbers will be formatted as one string, and not multiple arguments.

To make sure that you are in a bash command prompt, run this command in your terminal:
```bash
bash
```

## 📚 Resources
### Documentation & References
- The sorting algorithm Wikipedia page (https://en.wikipedia.org/wiki/Sorting_algorithm)

### Use of AI in This Project
#### AI assistance was used only for:

- Help writing and structuring this README.md

- Help understand different aspects of algorithms

- Some testing (notoriously for the parsing)

#### AI was not used for:

- Coding

- The structure

- Designing algorithms

All implementation logic was written by hand.

## 🧠 Algorithms choice 

The core challenge of `push_swap` is not just sorting, but figuring out how to adapt some sorting algorithms to the restrictions of the subject.

Because of the Radix choice for the complex algorithm, we decided to implement an "index" transformation on the numbers. This transformation is however implemented in our parsing, and is therefore applied to the list of numbers itself. Considering that it doesn't affect under any conditions the other algorithms, we considered that it would not be a problem, and that it would even be a bit optimized to use the "index" system for the whole 3 algorithms.

**Example of the "index transformation" :**
	
	{81, -364, 0, 71815, 5, 74} -->  {4, 0, 1, 5, 2, 3}

They remain in the same order, but are just represented differently.

---

### **1. Simple sort (O(n^2)) - Selection sort**

The Selection sort is a sorting algorithm that easily applies to `push_swap`. It already works with 2 sublists in it's normal version, so no modification/adaptation is needed to implement it. Also it's quite easy to optimize it a bit.

**Sorting logic :**

Pushes every element of the stack A into the stack B. Then searches for the highest element in B, to push it in A. When pushed, it then searches for the second-highest element, ect... Until the stack B is empty. Moreover, some optimizations are implemented for rotations (`rb`/`rrb`), and if the searched element - 1 is found (pushing it to A, then executing `sa` when the element itself is found and pushed).

---

### **2. Medium sort (O(n√n)) - Chunk sort / Bucket sort**

This Chunk / Bucket sort adaptation to `push_swap` is also pretty simple to understand, and uses some of the principles already implemented in the simple sort. Like optimized rotations (choosing which to use between ra/rb and rra/rrb), or even the part after the bucket/chunk creation which also is very similar.

**Sorting logic :**

Pushes every element of the stack A into the stack B, but only pushing a range of numbers, which are the "buckets"/"chunks" of size `√number_of_elements * 2`. Instead of just pushing into B the element at the top of A, search for every element of a bucket to push them into B. And do so for every bucket, starting with the one containing the smallest number. 

Then, the same logic as for the simple sort is applied, with optimized rotations on B, to find the next element to push into A. But because of the "pre-sorting" of the numbers into buckets, this algorithm is way more efficient.

---

### **3. Complex sort (O(n log n)) - Radix sort (LSD) | Binary version**

The Radix isn't the most optimized complex algorithm for `push_swap` in terms of operations number. But in terms of time complexity, it is the best possible considering the subject (2 stacks + limited operations), and considering that it is a non-comparative algorithm. This algorithm fits perfectly the `push_swap`'s logic and also is very intuitively implementable.

**Sorting logic :**

At start, the highest number, which is the number with the highest "binary length", is searched. It's "binary length" (4 == 100(binary) so it's "length" is 3) is then used to know how many times the function should loop onto the sequence of numbers in A. This is a "LSD" Radix, which implies that it will start by observing the *Least Significant Bit* (meaning the first, reading from right to left). 

The first bit of the element at the top of A will then be observed. If it is a 1, the element will rotate to the bottom of A (`ra`). In the other case (the bit is 0), the element will be pushed to B (`pb`). And every number will be observed and treated this way. Once they've all been processed. The elements in B will be pushed back to A. Then the same operations will be executed on the second least significant bit (the second, reading from right to left). And ect.. Until the last bit of the number with the highest "binary length" is processed. 

And the list is finally sorted, without comparing any numbers. This specific functioning allows the Radix function to always do exactly the same number of operations if the number of elements stays the same (and using the index method).

---

### Complexity Overview

Strategy | Algorithm | Time Complexity | Best Use Case
:--- | :--- | :--- | :--- |
Simple | Selection Sort | O(n^2) | Small stacks / Low disorder
Medium | Chunk/bucket sort | O(n√n) | Medium disorder
Complex | Radix sort (LSD) | O(n log n) | Large stacks / High disorder

## 👥 Contributions

Contributor | Primary Focus | Key responsabilities
:--- | :--- | :--- |
yghergho | Core & Infrastructure | Stack operations (sa, pa, ra, etc.). Parsing numbers (overflows, duplicates ...). Error handling,  Flag system, Performance Benchmark (--bench) management.
ayteyssi | Algorithms | Implementation and optimization of the 3 sorting strategies: Simple (Selection), Medium (Chunk/Bucket), and Complex (Radix). Implemented the checker for the bonus part.

### Collaboration Breakdown

- Integration: Connecting the parsing output with the sorting logic using the "index transformation" system.

- Architecture: Jointly designed the stack structures and the index transformation logic. 

- Bonuses: We collaborated closely to develop the checker program, ensuring it correctly interprets the instructions and validates the final stack state.

- Testing: Cross-testing each other's work to ensure the parsing was bulletproof and the algorithms were efficient.

- Testing: Collaborative stress-testing using shuf and custom scripts to ensure no memory leaks (Valgrind) and 100% sorting accuracy.

- Documentation: Technical writing and README structuring.

## ✅ Bonus

A checker for `push_swap`.

### Description

---

The bonuses are quite simple: create a checker program that receives the same stack of numbers as `push_swap`, in parameter. Then read the standard input to apply the instructions given (by a `push_swap` program, or manually). To finish, check if the final stack is sorted, printing "OK" if it is, or "KO" if not.

### Instructions

---

#### Compilation

The bonus can be compiled by running the following command at the root of the project's directory:

```bash
$> make bonus
```

This will generate the executable `checker`.

---

#### Running the Program

The `checker` can be used to see if the output of `push_swap` is sorted, and that the stack B is empty.

```bash
$> ARG="2 8 7 0 3 5"; ./push_swap $ARG | ./checker $ARG
```

*The command above should aswell be executed in a bash terminal, not zsh.*

The program then outputs "OK" or "KO" on the standard output. Also the parsing will check if the given arguments respect what `push_swap` can handle. And the instructions will also be checked. If an error occurs, the program will end and display `Error\n` on the standard error output. Don't give the flags you used in `push_swap`'s arguments to the checker. It will be considered as an error.

Keep in mind that using the flag "--bench" on `push_swap` doesn't prevent the checker from functioning correctly. The output of bench is displayed on `stderr`, which isn't read by the checker.

---

**Using the checker without push_swap:**

The checker also is usable by manually giving the instructions on the stack using inputs in the terminal. Use `Ctrl` + `d` to tell the program that it can now check if the stack is sorted.

Example :

```bash
$> ./checker 7 8 1 0 6
```

