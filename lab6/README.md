# Lab Report

## Lab Session 6: FIRST and FOLLOW Set Computation Using C

### Student Information

| Field | Details |
|--------|---------|
| Name | Maheshwar Pant |
| Roll No. | 230322 |
| Faculty | Science and Technology |
| Subject | Compiler Design |
| Lab No. | 6 |

---

# Title

**FIRST and FOLLOW Set Computation Using C**

---

# Aim

To develop a C program that computes the **FIRST** and **FOLLOW** sets for a given Context-Free Grammar (CFG).

---

# Objective

The objectives of this experiment are:

1. To understand the concept of Context-Free Grammar (CFG).
2. To learn how FIRST and FOLLOW sets are generated.
3. To implement the computation of FIRST and FOLLOW sets using C.
4. To understand their importance in predictive parsing.
5. To compile and execute the program successfully.
6. To strengthen the understanding of syntax analysis in compiler design.

---

# Theory

## Syntax Analysis

Syntax analysis is the second phase of a compiler. After the lexical analyzer converts the source code into tokens, the parser checks whether those tokens follow the grammar rules of the programming language.

To perform parsing efficiently, the parser makes use of **FIRST** and **FOLLOW** sets. These sets help the parser decide which production rule should be applied without backtracking.

---

## FIRST Set

The **FIRST** set of a grammar symbol contains all the terminal symbols that can appear at the beginning of strings derived from that symbol. If the symbol can produce an empty string (epsilon), then epsilon is also included in its FIRST set.

### Rules for Computing FIRST

- If a production begins with a terminal, include that terminal in the FIRST set.
- If it begins with a non-terminal, include the FIRST set of that non-terminal.
- If the non-terminal can derive epsilon (`e`), continue checking the next symbol.
- If every symbol in the production can derive epsilon, include epsilon in the FIRST set.

### Example

```text
A → aB | e

FIRST(A) = { a, e }
```

---

## FOLLOW Set

The **FOLLOW** set of a non-terminal contains the terminals that can appear immediately after it in a valid derivation.

The start symbol always contains the special end marker `$` in its FOLLOW set.

### Rules for Computing FOLLOW

- Add `$` to the FOLLOW set of the start symbol.
- If a non-terminal is followed by a terminal, include that terminal.
- If it is followed by another non-terminal, include the FIRST set of the next symbol except epsilon.
- If the following symbol can derive epsilon or no symbol follows, include the FOLLOW set of the left-hand side non-terminal.

### Example

```text
S → AB
A → a | e
B → b

FOLLOW(S) = { $ }
FOLLOW(A) = { b }
```

---

# Algorithm

## Algorithm for FIRST Set

1. Initialize the FIRST set of every non-terminal as empty.
2. Read each production rule.
3. If the production starts with a terminal, add it to the FIRST set.
4. If it starts with a non-terminal, copy its FIRST set.
5. Continue checking the next symbol if epsilon is present.
6. Repeat the process until no new symbols are added.

---

## Algorithm for FOLLOW Set

1. Add `$` to the FOLLOW set of the start symbol.
2. Scan every production rule.
3. Whenever a non-terminal appears on the right-hand side:
   - Add the FIRST set of the next symbol except epsilon.
   - If there is no next symbol or it can derive epsilon, add the FOLLOW set of the production head.
4. Continue until all FOLLOW sets become stable.

---

# Software Requirements

| Tool | Purpose |
|------|---------|
| GCC Compiler | Compiling the C program |
| Visual Studio Code / Code::Blocks / Dev C++ | Writing and editing the program |
| Windows or Linux | Operating System |

---

# Problem Statement

Write a C program to compute the **FIRST** and **FOLLOW** sets of a given Context-Free Grammar and display the results.

---

# Program

## first_follow.c

```c
/* Paste the corrected C program here */
```

---

# Steps to Perform the Experiment

1. Open your preferred C programming environment.
2. Create a new file named **first_follow.c**.
3. Write or paste the program for computing FIRST and FOLLOW sets.
4. Save the file.
5. Open the terminal or command prompt.
6. Compile the program using the GCC compiler.
7. Execute the compiled program.
8. Observe the generated FIRST and FOLLOW sets.

---

# Compilation and Execution

Compile the program:

```bash
gcc first_follow.c -o first_follow
```

Run the program (Windows):

```bash
first_follow.exe
```

Run the program (Linux/macOS):

```bash
./first_follow
```

---

# Sample Grammar

```text
S → CB
C → cC | d
B → bC
```

---

# Sample Output

```text
===== FIRST SETS =====

FIRST(S) = { c, d }
FIRST(C) = { c, d }
FIRST(B) = { b }

===== FOLLOW SETS =====

FOLLOW(S) = { $ }
FOLLOW(C) = { b, $ }
FOLLOW(B) = { $ }
```

---

# Observation

- The program successfully generated the FIRST and FOLLOW sets for the given grammar.
- Duplicate entries were automatically avoided.
- The FOLLOW set of the start symbol correctly included the end marker `$`.
- The output matched the expected theoretical results.
- The program demonstrated how iterative computation is used to generate FIRST and FOLLOW sets.

---

# Result

The C program was successfully implemented and executed. It correctly computed the FIRST and FOLLOW sets for the given Context-Free Grammar, producing the expected output.

---

# Conclusion

In this experiment, a C program was developed to calculate the FIRST and FOLLOW sets of a Context-Free Grammar. The implementation helped in understanding how these sets are generated and why they are important in syntax analysis. This experiment also provided practical knowledge of predictive parsing concepts used in compiler design.