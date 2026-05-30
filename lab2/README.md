# Lab Report

## Lab Session 2: Lexical Analyzer for Token Recognition Using Flex

### Student Information

| Field    | Details                |
| -------- | ---------------------- |
| Name     | Maheshwar Pant         |
| Roll No. | 230322                 |
| Faculty  | Science and Technology |
| Subject  | Compiler Design        |
| Lab No.  | 2                      |

---

# Title

**Lexical Analyzer for Token Recognition Using Flex**

---

# Aim

To design and implement a lexical analyzer using Flex that reads a C-like program and identifies various tokens such as:

* Keywords
* Identifiers
* Operators
* Numbers
* Special Symbols
* Separators

---

# Objective

The objectives of this laboratory session are:

1. To understand the concept of lexical analysis in compiler design.
2. To learn the role of tokens in source code processing.
3. To use Flex for generating lexical analyzers automatically.
4. To recognize different token categories from source code.
5. To compile and execute a lexical analyzer using GCC and Flex.
6. To understand the first phase of a compiler.

---

# Theory

## Introduction to Compiler

A compiler is a software program that translates source code written in a high-level programming language into machine code or intermediate code. Compilation occurs through several phases:

1. Lexical Analysis
2. Syntax Analysis
3. Semantic Analysis
4. Intermediate Code Generation
5. Code Optimization
6. Code Generation

The lexical analyzer is the first phase of a compiler.

---

## Lexical Analysis

Lexical Analysis is the process of reading source code character by character and grouping them into meaningful units called **tokens**.

The lexical analyzer scans the input program and converts sequences of characters into tokens that can be understood by later compiler phases.

### Functions of Lexical Analyzer

* Removes white spaces and comments.
* Identifies tokens.
* Reports lexical errors.
* Passes tokens to the parser.

---

## Tokens

A token is the smallest meaningful unit of a program.

### Types of Tokens in C

### Keywords

Reserved words that have predefined meanings.

Examples:

```c
int
float
if
else
return
while
for
```

### Identifiers

Names given to variables, functions, arrays, etc.

Examples:

```c
a
sum
total_marks
calculateArea
```

### Operators

Symbols used to perform operations.

Examples:

```c
+
-
*
/
=
==
!=
<=
>=
>
<
```

### Numbers

Numeric constants.

Examples:

```c
10
25
3.14
100
```

### Separators and Special Symbols

Used to separate program constructs.

Examples:

```c
;
(
)
{
}
,
[
]
```

---

# Flex (Fast Lexical Analyzer Generator)

Flex is a tool used to generate lexical analyzers automatically.

Instead of writing the scanner manually, programmers define patterns using regular expressions, and Flex generates the corresponding C code.

### Advantages of Flex

* Automatic scanner generation.
* Faster development.
* Easy maintenance.
* Supports regular expressions.
* Widely used in compiler construction.

---

## Structure of a Flex Program

Every Flex file consists of three sections separated by `%%`.

```text
Definitions
%%
Rules
%%
User Code
```

### Definitions Section

Contains:

* Header files
* Variable declarations
* Regular expression definitions

### Rules Section

Contains:

* Pattern matching rules
* Actions to be performed when a pattern matches

### User Code Section

Contains:

* Main function
* Additional helper functions

---

# Software Requirements

| Tool            | Purpose                    |
| --------------- | -------------------------- |
| Flex            | Lexical Analyzer Generator |
| GCC             | C Compiler                 |
| Windows / Linux | Operating System           |
| WinFlexBison    | Flex and Bison Package     |

---

# Installation of WinFlexBison

1. Download WinFlexBison from the official GitHub release page.
2. Extract the ZIP file to a permanent directory.
3. Ensure the following files are available:

```text
win_flex.exe
win_bison.exe
FlexLexer.h
data/
```

4. Add the installation path to the System PATH environment variable.
5. Verify installation using:

```bash
win_flex --version
```

---

# Problem Statement

Design a lexical analyzer using Flex that identifies:

1. Keywords
2. Identifiers
3. Numbers
4. Operators
5. Separators
6. Unknown symbols

from a given C-like source program.

---

# Program

## tokenizer.l

```c
%{
#include <stdio.h>
#include <string.h>

int line_no = 1;
%}

DIGIT      [0-9]
ID         [a-zA-Z_][a-zA-Z0-9_]*
KEYWORD    int|float|if|else|return
OP         ==|!=|<=|>=|\+|\-|\*|\/|>|=
SEPARATOR  [;,(){}]

%%

{KEYWORD}      { printf("Keyword: %s\n", yytext); }
{ID}           { printf("Identifier: %s\n", yytext); }
{DIGIT}+       { printf("Number: %s\n", yytext); }
{OP}           { printf("Operator: %s\n", yytext); }
{SEPARATOR}    { printf("Separator: %s\n", yytext); }

\n             { line_no++; }
[ \t]          ;

.              { printf("Unknown symbol: %s\n", yytext); }

%%

int main()
{
    printf("Enter the code (Ctrl+Z or Ctrl+D to end input):\n");
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}
```

---

# Compilation and Execution Steps

Generate lexical analyzer:

```bash
win_flex tokenizer.l
```

Compile generated C file:

```bash
gcc lex.yy.c -o tokenizer
```

Run the program:

```bash
./tokenizer
```

---

# Sample Input

```c
int a = 5;

float b = a + 10;

if (b > 10)
{
    return b;
}
```

---

# Sample Output

```text
Keyword: int
Identifier: a
Operator: =
Number: 5
Separator: ;

Keyword: float
Identifier: b
Operator: =
Identifier: a
Operator: +
Number: 10
Separator: ;

Keyword: if
Separator: (
Identifier: b
Operator: >
Number: 10
Separator: )

Separator: {
Keyword: return
Identifier: b
Separator: ;
Separator: }
```

---

# Observation

* Flex successfully recognized all valid tokens.
* Keywords, identifiers, operators, numbers, and separators were classified correctly.
* Unknown characters were detected separately.
* The lexical analyzer ignored spaces and tab characters.
* Source code was scanned efficiently using regular expressions.

---

# Result

A lexical analyzer was successfully designed and implemented using Flex. The analyzer correctly recognized and classified keywords, identifiers, numbers, operators, separators, and unknown symbols from a C-like source program.

---

# Conclusion

This experiment demonstrated the implementation of a lexical analyzer using Flex. The lexical analyzer acts as the first phase of a compiler and converts source code into meaningful tokens. Through this experiment, the concepts of lexical analysis, token recognition, regular expressions, and scanner generation using Flex were successfully understood and implemented.

---
