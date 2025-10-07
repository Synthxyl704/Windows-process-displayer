#include <windows.h>
#include <psapi.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h> 
#include <string.h>

void listProcesses() {
   DWORD processIDs[1024], cbNeeded, processCount;   // DWORD - var to hold unsigned ints/numbers  |  stores process IDs
   HANDLE hProcess;                                  // HANDLE - processes or files                |  stores the no of processes
   HMODULE hModule;                                  // holds the info of the process/modules      |  ????
   char processName[MAX_PATH];                       // MAX_PATH - 260 characters / 32767 on my m/c
   PROCESS_MEMORY_COUNTERS pmc;                      // Structure to hold memory information

   while (true == true) {
    if (!EnumProcesses(processIDs, sizeof(processIDs), &cbNeeded)) {       // if this shit fails/is NULL it returns 
        puts("[Error]: Failed to enumerate or some shit");                 //                          <-----| this
        return;
    }

    processCount = (cbNeeded / sizeof(DWORD));                               // gets the amount of processes active

    system("cls");                                                           // cls = clear screen
    
    for (DWORD inc = 0; inc < processCount; inc += 1) {
        if (processIDs[inc] != 0) {                            // if the PID is not 0 it will execute the compound block
            hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, 
                                FALSE,
                                processIDs[inc]);
                
        // penProcess = opens the specific process using its PID
        // PROCESS_QUERY_INFO = requests for the data inside the PID
        // PROCESS_VM_READ = reads the data inside the process

        // now, if the process is read successfully, we'd want to move on, so if the hProcess is not NULL, 
        // we will close it with syntax: CloseHandle(hProcess)

            if (hProcess != NULL) {
                if (EnumProcessModules(
                    hProcess,
                    &hModule,
                    sizeof(hModule),
                    &cbNeeded)) {                                     // print the PID by [%lu] not [%d]
                        if (GetModuleBaseName(hProcess,               // the process the module contains
                                            hModule,                  // the module which stores the file
                                            processName,              //process name
                                            sizeof(processName))) {
                                                SIZE_T memoryUsage = 0;
                                                if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
                                                    memoryUsage = pmc.WorkingSetSize;
                                                }
                                                printf("ProcessID: [%lu]\tProcess name: [%s]\t\tMemory: [%.2f MB]\n", 
                                                    processIDs[inc], 
                                                    processName, 
                                                    (float) memoryUsage / (1024 * 1024));
                                            }    // close GetModulesBaseName
                    }                            // close EnumProcessModules
                CloseHandle(hProcess);           // close the process after printing it for reiteration
            } 
                                                 // EnumProcessModules = loads the first module
                                                 // GetModuleBaseName  = reads the name of the module

        }                                        // stop printing the processes further
    }                                            // close the iterating statement 
    printf("\n[%d] processes returned\n", processCount);
    printf("\nuse [CTRL + C] for exitting the terminal\n\n");
    
    Sleep(1700);  // Wait 1.69s before next update
  }             
}

int main(int argc, char** argv[]) {

    printf("\n-----------------------------\n");
    printf("   E2+7 | Process terminal\n");
    printf("-----------------------------\n\n");

    printf("Automatically displaying running processes with memory usage | Press [Ctrl+C] to exit.\n\n");

    listProcesses();

    return EXIT_SUCCESS;
}
