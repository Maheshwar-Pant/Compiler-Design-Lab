# Lab Session 4: Arithmetic Expression Parser Using Flex and Yacc/Bison

## Student Information

| Field | Details |
| --- | --- |
| Name | Maheshwar Pant |
| Roll No. | 230322 |
| Faculty | Science and Technology |
| Subject | Compiler Design |
| Lab No. | 4 |

---

## Title

Arithmetic Expression Parser Using Flex and Yacc/Bison

---

## Aim

To design and implement a parser for arithmetic expressions using Flex for lexical analysis and Yacc/Bison for syntax analysis.

---

## Objective

The main objectives of this lab are:

1. To understand the role of lexical analysis in a compiler.
2. To learn how a parser checks the syntax of arithmetic expressions.
3. To implement expression grammar using Yacc/Bison.
4. To tokenize numbers, operators, and parentheses using Flex.
5. To compile and run the complete parser successfully.

---

## Concept

A compiler performs several phases to translate source code into machine-readable form. The first phase is lexical analysis, where the input is divided into tokens. The next phase is syntax analysis, where the tokens are checked against a grammar.

In this lab:

- Flex is used to recognize tokens such as numbers and arithmetic operators.
- Yacc/Bison is used to define the grammar for arithmetic expressions.
- The parser evaluates expressions such as:
  - 3+4*2
  - (3+4)*2
  - 10/5+7

---

## Files in This Lab

- key.l: Flex program for token generation.
- y.y: Yacc/Bison grammar for arithmetic expressions.
- y.tab.c and y.tab.h: Generated parser files.
- lex.yy.c: Generated lexical analyzer file.
- result.exe: Executable output of the program.

---

## How to Compile and Run

Run the following commands in the lab4 folder:

```bash
flex key.l
bison -dy y.y
gcc lex.yy.c y.tab.c -o result
./result
```

On Windows, you may run the executable as:

```bash
result.exe
```

Press Ctrl+Z (Windows) or Ctrl+D (Linux) to exit the program.

---

## Result

The program accepts arithmetic expressions, parses them according to the grammar, and prints the evaluated result.

---

## Conclusion

This lab demonstrates how lexical analysis and syntax analysis work together in a compiler. It also shows how Flex and Yacc/Bison can be used to build a simple expression parser.
