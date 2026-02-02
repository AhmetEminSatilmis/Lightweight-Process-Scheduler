# Lightweight Process Scheduler

A simple operating system kernel simulation written in C to understand how computers manage tasks.

## 🎯 Project Goal
The main goal of this project is to learn how **Context Switching** and **Process Scheduling** work at a low level, without using external libraries.

## ⚙️ Key Features
* **Task Control Block (TCB):** Manages process states (ID, Stack Pointer, Registers).
* **Context Switching:** Uses `ucontext.h` to save and restore CPU state.
* **Round-Robin Scheduling:** Runs tasks in a circular order to simulate multitasking.
* **Manual Memory Management:** Allocates a separate stack for each task using `malloc`.

## 🚀 How to Run (Linux/WSL)

1. **Compile the code:**
   ```bash
   gcc main.c -o os_sim
   ./os_sim
    
## 🧠 What I Learned
How the CPU switches between tasks using registers.

Managing stack memory for different processes.

Implementing a basic scheduling algorithm in C.
