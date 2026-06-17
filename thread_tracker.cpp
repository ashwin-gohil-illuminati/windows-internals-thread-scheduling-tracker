#include <windows.h>
#include <iostream>


/*
First refer the coursework for this program

Compilation instructions :
x86_64-w64-mingw32-g++ thread_tracker.cpp -o thread_tracker.exe -O0 -g -static

The above is compiled under linux and the executable is tested in windows enterprise ltsc vm.
This program is to be tested with a tool sysinternals process explorere to see the thread id and state.

*/


// This is the function our secondary worker thread will execute
DWORD WINAPI WorkerThread(LPVOID lpParam) {
    std::cout << "\n[Worker Thread] I have been awakened by the OS Scheduler! Executing..." << std::endl;
    return 0;
}

int main() {
    std::cout << "[*] Main Thread: Asking the OS to create a secondary worker thread..." << std::endl;

    DWORD threadId;
    
    // We create the thread, but tell the OS to immediately SUSPEND it.
    HANDLE hThread = CreateThread(
        NULL,                   // Default security
        0,                      // Default stack size
        WorkerThread,           // The function the thread should run
        NULL,                   // Parameters to pass to the function
        CREATE_SUSPENDED,       // The vital flag: Do not let the Scheduler run this yet
        &threadId               // Output variable to store the Thread ID
    );

    if (hThread == NULL) {
        std::cout << "[-] Failed to create thread. Error: " << GetLastError() << std::endl;
        return 1;
    }

    std::cout << "[+] Thread created successfully inside the Kernel!" << std::endl;
    std::cout << "[+] New Thread ID (TID): " << threadId << std::endl;
    std::cout << "[+] State: Suspended (The OS Scheduler is ignoring it)" << std::endl;

    std::cout << "\n[*] Go to Process Explorer -> Double-click this process -> Go to the 'Threads' tab." << std::endl;
    std::cout << "[*] Look for our new Thread ID and check its state." << std::endl;
    std::cout << "[*] Press Enter to call ResumeThread() and wake it up..." << std::endl;
    std::cin.get();

    std::cout << "[*] Main Thread: Waking the worker thread up..." << std::endl;
    ResumeThread(hThread); // This tells the OS Scheduler it is allowed to run

    // We must wait for the worker thread to finish before closing the main program
    WaitForSingleObject(hThread, INFINITE);

    // Applying our Chapter 2 knowledge: Close the handle to prevent a leak!
    CloseHandle(hThread);
    std::cout << "[*] Worker thread finished. Handle closed. Exiting." << std::endl;

    return 0;
}