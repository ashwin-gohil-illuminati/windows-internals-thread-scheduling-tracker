![Language](https://img.shields.io/badge/Language-C++-blue.svg)
![Core](https://img.shields.io/badge/Core-Windows_Internals-red.svg)

---

## 📂 Thread Scheduling & Quantums Tracker

### 📝 Description
Writing high-performance, multithreaded C++ code requires a strict understanding of the difference between a Process and a Thread. A Process is merely a container—holding memory, security tokens, and handle tables—but it does not execute code. Threads are the actual execution units. When dozens of threads run concurrently on limited CPU cores, the Windows Kernel's Scheduler rapidly pauses and resumes them, granting each a tiny slice of CPU time called a "Quantum." This program demonstrates this mechanism by explicitly spawning a secondary worker thread but forbidding the OS Scheduler from granting it any CPU time until manually instructed.

### 🎯 Objective
To tangibly observe the Windows Kernel's thread scheduling lifecycle by deliberately creating a thread in a `Suspended` state, tracking its Thread ID (TID) in the kernel, and manually triggering its execution using Win32 APIs.

### 🧠 Major Underlying Concepts
* **Process vs. Thread Distinction:** Understanding that processes provide the environment, but threads execute the instructions. Every process has at least one Main Thread.
* **The Scheduler & Quantums:** The Windows Kernel continuously cycles thread states (Running, Waiting, Suspended). Mismanaging these states in enterprise applications leads to massive CPU overhead via context switching, race conditions, or deadlocks.
* **Calling Conventions (`WINAPI`):** Using the `WINAPI` macro (`__stdcall`) dictates exactly how the Windows Kernel expects parameters to be pushed to the stack and who is responsible for memory cleanup. Omitting this causes severe memory stack misalignment and instant runtime crashes.
* **DWORD Return Codes:** A `DWORD` (Double Word) is a 32-bit unsigned integer. Thread functions return this 32-bit exit code to the OS, allowing the parent program to later retrieve it via `GetExitCodeThread` to verify success or failure.

### 🛠️ Tool Usage & Physical Justification
* **Tool Used:** Sysinternals Process Explorer
* **What to Look For:** Run the program and note the new Thread ID (TID) printed in the console. Open Process Explorer, double-click the target process, and navigate to the "Threads" tab (or view the lower pane). Match the TID and inspect its current state.
* **Physical Justification:** Upon creation, Process Explorer will display the exact TID with its state explicitly marked as "Suspended" (or showing a suspend count). This proves the OS allocated the thread but withheld execution. When the user presses Enter in the console, calling `ResumeThread()`, Process Explorer instantly updates: the suspended state clears, the thread executes its custom function, and it is safely destroyed and removed from the active thread list.

---
