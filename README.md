# Simple ATM (C)

A modular C program that simulates a basic ATM for a single user.

## Features

- **Check Balance** – view current account balance  
- **Deposit** – add a positive amount  
- **Withdraw** – subtract a positive amount (only if sufficient funds)  
- **Exit** – quit gracefully  
- **Validation** – amounts must be positive; withdrawals can’t exceed balance  
- **Robust I/O** – safe line-based input parsing and integer (cents) money math

## How It Meets the Assignment Objectives

- **Variables, control structures, functions:** Uses separate functions for `check_balance`, `deposit`, `withdraw`, plus input utilities; switch-case and loops for flow.
- **Modular program design:** Operations are encapsulated in clearly named functions.
- **I/O operations:** Line-based input with validation and helpful prompts.
- **Conditional logic & loops:** Menu loop continues until user selects Exit; validations use if/else.

## Build & Run

```bash
# Build (C99 is fine; math library required for llround)
gcc -std=c99 -Wall -Wextra -O2 atm.c -o atm -lm

# Run
./atm