# Arbitrary Precision Calculator (APC)

## Introduction
The Arbitrary Precision Calculator (APC) is a C-based project developed to perform arithmetic operations on very large numbers beyond the limits of standard integer data types.

This project uses a Doubly Linked List to store individual digits and perform arithmetic operations.

## Objective
To implement arithmetic operations on large numbers using C programming, Doubly Linked Lists, pointers, structures and dynamic memory allocation.

## Technologies Used
- C Programming
- Doubly Linked List
- Dynamic Memory Allocation
- Pointers
- Structures
- Command Line Arguments
- Data Structures

## Features
- Addition of large numbers
- Subtraction of large numbers
- Multiplication of large numbers
- Division of large numbers
- Support for positive and negative numbers
- Leading zero removal
- Command-line argument validation
- Division-by-zero validation

## Data Structure Used

### Doubly Linked List

Each node contains three members:

- `prev` – Pointer to the previous node.
- `data` – Stores an individual digit.
- `next` – Pointer to the next node.

A separate sign node is maintained to represent positive and negative numbers.

## Arithmetic Operations

### 1. Addition (+)
Performs addition of two large numbers using carry propagation.

### 2. Subtraction (-)
Performs subtraction using borrow operations.

### 3. Multiplication (x)
Performs multiplication using digit-by-digit multiplication and carry handling.

### 4. Division (/)
Performs division using repeated subtraction.

## Project Structure

```text
Arbitrary-Precision-Calculator/
│
├── main.c
├── apc.h
├── validation.c
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
└── Makefile
