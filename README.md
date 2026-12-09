# Arbitrary Precision Calculator (APC)

## Description
An Arbitrary Precision Calculator performs arithmetic operations on numbers that exceed the storage limits of standard C data types. It handles large numbers by storing and processing individual digits using doubly linked lists, avoiding overflow limitations.

## Features
- Supports arithmetic operations:
  - Addition (+)
  - Subtraction (-)
  - Multiplication (*)
  - Division (/)
- Handles numbers larger than standard integer data types.
- Performs digit-by-digit arithmetic operations.
- Uses doubly linked lists for dynamic storage and processing of digits.
- Handles carry, borrow, and number comparison operations.

## Technologies Used
- C Programming
- Pointers and Structures
- Doubly Linked Lists
- Dynamic Memory Allocation
- Modular Programming
- Multiple File Compilation

## Data Structure Used
**Doubly Linked List**

Each node stores a digit of the input number, allowing large numbers to be processed without depending on standard integer data type limits.

## Project Structure
- `main.c` – Main function and operation selection.
- `apc.h` – Header file containing structure definitions and function declarations.
- Operation-specific source files – Implement arithmetic operations.
- `Makefile` – Automates compilation.

## Compilation
```bash
make
```

## Execution
```bash
./apc 12345678901234567890 + 98765432109876543210
```

## Learning Outcomes
- Understanding and implementing doubly linked lists.
- Performing arithmetic operations on large numbers.
- Improving pointer manipulation and dynamic memory allocation skills.
- Developing modular and reusable C programs.
- Strengthening problem-solving skills through digit-level arithmetic logic.
