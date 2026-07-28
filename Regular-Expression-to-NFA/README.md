# Regular Expression to NFA

## Overview

This project implements the conversion of a **Regular Expression (RE)** into an equivalent **Non-deterministic Finite Automaton (NFA)** using **Thompson's Construction Algorithm**.

The program constructs an NFA by processing the regular expression and applying the corresponding construction rules for each operator.

---

## Features

- Supports operands (symbols)
- Supports union (`|`)
- Supports concatenation (`.`)
- Supports Kleene star (`*`)
- Generates the corresponding NFA
- Displays the transitions of the constructed automaton

---

## Algorithm Used

**Thompson's Construction Algorithm**

The algorithm recursively builds small NFAs for individual symbols and combines them using ε-transitions based on the operators present in the regular expression.

---

## Project Structure

```
Regular-Expression-to-NFA/
├── main.cpp
└── README.md
```

---

## How to Run

### Compile

```bash
g++ main.cpp -o main
```

### Execute

```bash
./main
```

On Windows:

```bash
main.exe
```

---

## Input

A valid regular expression.

### Example

```
(a|b)*.a
```

---

## Output

The program constructs the corresponding NFA and displays its states and transitions.

---

## Concepts Covered

- Regular Expressions
- Finite Automata
- Thompson's Construction
- ε-Transitions
- Compiler Construction

---

## Language

- C++

---
