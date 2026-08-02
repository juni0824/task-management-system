/**
 * @file main.cpp
 * @brief Entry point of the Task Management System.
 *
 * This file contains the program's main function. It creates an
 * instance of TaskManagementSystem and starts the command-line
 * interface (CLI) by calling the run() method.
 */
#include "TaskManagementSystem.h"

int main()
{
    TaskManagementSystem system;
    system.run();
    return 0;
}