C++ Developer Assessment Tasks

Folder Structure
- task_1/main.cpp : Recursive directory traversal and extension summary
- task_2/main.cpp : Keyword detection and percentage analysis
- task_3/main.cpp : File relocation to processed/ with logging
- task_4/main.cpp : Windows system info reporter (WinAPI)

Build Instructions
Linux / macOS (Task 1-3 and non-Windows fallback for Task 4)
1. g++ -std=c++17 -O2 -Wall -Wextra -pedantic task_1/main.cpp -o task_1/task1
2. g++ -std=c++17 -O2 -Wall -Wextra -pedantic task_2/main.cpp -o task_2/task2
3. g++ -std=c++17 -O2 -Wall -Wextra -pedantic task_3/main.cpp -o task_3/task3
4. g++ -std=c++17 -O2 -Wall -Wextra -pedantic task_4/main.cpp -o task_4/task4

Windows (MSVC Developer Command Prompt)
1. cl /std:c++17 /EHsc task_1\main.cpp /Fe:task_1\task1.exe
2. cl /std:c++17 /EHsc task_2\main.cpp /Fe:task_2\task2.exe
3. cl /std:c++17 /EHsc task_3\main.cpp /Fe:task_3\task3.exe
4. cl /std:c++17 /EHsc task_4\main.cpp /Fe:task_4\task4.exe

Run Instructions
Task 1
- ./task_1/task1 <directory_path>
- If no path is provided, current directory is used.

Task 2
- ./task_2/task2 <input_file>
- Or run without arguments and provide text via stdin.

Task 3
- ./task_3/task3 <directory_path>
- Program scans files, relocates matching files to <directory_path>/processed/, and appends logs to processed/log.txt.

Task 4
- On Windows: run task_4\task4.exe
- On non-Windows: binary prints a message that this task must run on Windows.

Libraries Used
- Standard C++17 library headers only.
- Task 4 additionally uses WinAPI header windows.h (Windows only).

Known Limitations
- Task 2/3 tokenize words using alphanumeric characters; symbols are treated as separators.
- Task 3 attempts text-mode scanning; binary files with embedded keyword bytes are not specially handled.
- Exact Windows marketing name (e.g., "Windows 11") is not derived; version/build are reported directly.

Environment Used
- OS: Linux ubuntudev, kernel 6.8.0-94-generic (x86_64)
- Compiler: g++ (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0
- CPU: Intel(R) Xeon(R) CPU E5-2670 v2 @ 2.50GHz (1 vCPU available)
- RAM: 4474544 kB (~4.27 GB)
