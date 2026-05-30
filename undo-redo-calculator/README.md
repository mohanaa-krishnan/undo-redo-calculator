# Undo/Redo Calculator in C

A command-line calculator that supports undo and redo operations using stacks implemented with linked lists.

This project started as a small C program for practicing data structures. It demonstrates how stack operations can be used to store calculator history.

## Why I Built This

I built this project to understand how stacks can be used in real applications. Instead of only solving stack problems, I wanted to apply the concept to an undo/redo system like the ones used in editors and calculators.

## Features

- Apply calculator moves using `+`, `-`, `*`, and `/`
- Undo the most recent move
- Redo the most recently undone move
- Display the undo and redo stacks
- Uses structs, pointers, dynamic memory, and linked lists
- Stores both previous and next values for reliable undo/redo behavior

## Commands

```text
move        apply a new operation
undo        undo the last operation
redo        redo the last undone operation
state       show current value
undo_stack  show undo stack
redo_stack  show redo stack
help        show commands
quit        exit the program
```

## Example

```text
> move
Operator (+, -, *, /): +
Value: 10
Current value: 10

> move
Operator (+, -, *, /): *
Value: 3
Current value: 30

> undo
Current value: 10

> redo
Current value: 30
```

## Build and Run

Using GCC:

```bash
gcc src/main.c -o undo_redo_calculator
./undo_redo_calculator
```

On Windows PowerShell:

```powershell
gcc .\src\main.c -o undo_redo_calculator.exe
.\undo_redo_calculator.exe
```

## What I Learned

In this project, I learned how undo and redo can be implemented using two stacks.

The undo stack stores the moves that were already applied. If the user wants to go back to a previous state, the latest move is removed from the undo stack.

The redo stack stores moves that were undone. If the user changes their mind and wants the same move again, the move can be restored from the redo stack.

I also learned why the redo stack must be cleared after a new move. Once a new move is made, the old redo history is no longer valid because the calculation has taken a new path.

Each move is stored using a `struct`. The struct stores the operator, value, previous calculator value, next calculator value, and a pointer to the next move. Storing both previous and next values makes undo and redo easier and safer.

This project helped me practice:

- stacks
- linked lists
- structs
- pointers
- dynamic memory allocation using `malloc`
- memory cleanup using `free`
- input validation in C

## Future Improvements

- Add floating-point number support
- Add file saving for calculation history
- Add automated test cases
