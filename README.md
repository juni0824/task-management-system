# Task Management System

## Description
The Task Management System is a command-line application developed in C++ that allows users to manage projects, tasks, and users in an organized manner. The system supports creating, updating, deleting, and viewing projects and tasks, assigning tasks to users, tracking task activity through logs, and generating summary reports.

The application is designed using object-oriented principles and follows a modular architecture. It includes components such as ProjectManager, UserManager, ActivityLog, and ReportService, all coordinated by the main controller class TaskManagementSystem. The system also supports persistence by saving and loading data from a file.

---

## Running the Program (Executable Version)

For convenience, a precompiled Windows executable (.exe) is included.

### Instructions

1. Run the provided executable file.

2. When the Save option is used within the application, the program will create a file named:

   task_manager_state.txt

   This file will be generated in the same directory as the executable.

3. When the Load option is selected, the program will load the previously saved data from:

   task_manager_state.txt

This allows the system state, including projects, tasks, users, and related data, to persist between runs.

---

## Building the Project From Source

The project uses CMake as its build system and can be compiled on both Windows and Linux environments.

------------------------------------------------------------
Building on Windows
------------------------------------------------------------

1. Open a terminal in the project root directory.

2. Configure the project using CMake.

Choose the appropriate generator depending on your environment.

If using MinGW:

    cmake -S . -B build-windows -G "MinGW Makefiles"

If using Ninja:

    cmake -S . -B build-windows -G Ninja

If using Visual Studio 2022:

    cmake -S . -B build-windows -G "Visual Studio 17 2022"

3. Build the project:

    cmake --build build-windows

4. Run the program.

The compiled executable will typically be located inside the build-windows directory.  
Depending on the generator, it may appear in:

    build-windows/
    build-windows/Debug/
    build-windows/Release/

------------------------------------------------------------
Building on Linux
------------------------------------------------------------

1. Open a terminal in the project root directory.

The root directory should contain the following:

    include/
    src/
    CMakeLists.txt

2. Create a build directory:

    mkdir build
    cd build

3. Generate the build system using CMake:

    cmake ..

4. Compile the project:

    cmake --build .

or alternatively:

    make

5. Run the program:

    ./group23

------------------------------------------------------------
Notes
------------------------------------------------------------

- The program is a command-line task management system.
- The generated save file is:

    task_manager_state.txt

- This file is used by the program's Save and Load features.
- Make sure the executable has permission to create and access files in its directory.