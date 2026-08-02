#ifndef TASKMANAGEMENTSYSTEM_H
#define TASKMANAGEMENTSYSTEM_H

/**
 * @file TaskManagementSystem.h
 * @brief Declares the TaskManagementSystem class which coordinates the CLI task management system.
 *
 * TaskManagementSystem acts as the main controller of the application.
 * It coordinates the interactions between the ProjectManager,
 * UserManager, ActivityLog, and ReportService components.
 *
 * The class exposes the high-level operations used by the
 * command-line interface such as managing projects, tasks,
 * users, activity logs, and persistence operations.
 *
 * @author Abbas
 */

#include "ActivityLog.h"
#include "ProjectManager.h"
#include "ReportService.h"
#include "TaskTypes.h"
#include "UserManager.h"
#include <chrono>
#include <optional>
#include <string>


/**
 * @class TaskManagementSystem
 * @brief Central controller for the task management application.
 *
 * This class orchestrates all major subsystems of the program
 * including project management, task management, user management,
 * activity logging, reporting, and file persistence.
 */

class TaskManagementSystem
{
public:

    /**
     * @brief Constructs a TaskManagementSystem object.
     *
     * Initializes the main system controller and its core collaborators.
     */
    TaskManagementSystem();

    /**
     * @brief Starts the main command-line interface loop.
     *
     * Displays menus, reads user input, and dispatches commands to the
     * appropriate system operations until the user exits the program.
     */
    void run();

    /**
     * @brief Loads system data from a file.
     *
     * Reads persisted users, projects, and tasks from the specified file
     * and reconstructs the current system state.
     *
     * @param path Path to the input file.
     */
    void load(const std::string& path);

    /**
     * @brief Saves the current system state to a file.
     *
     * Writes all users, projects, and tasks to the specified file in a
     * format that can be reloaded later.
     *
     * @param path Path to the output file.
     */
    void save(const std::string& path) const;

    /**
     * @brief Creates a new project.
     *
     * Adds a new project with the given name and description to the system.
     *
     * @param name Name of the project.
     * @param description Description of the project.
     */
    void createProject(std::string name, std::string description);

    /**
     * @brief Displays all projects in the system.
     *
     * Shows the list of existing projects, typically including their IDs
     * and names.
     */
    void listProjects() const;
    /**
     * @brief Views details of a specific project.
     *
     * Displays comprehensive information about the project with the given ID.
     *
     * @param projectId ID of the project to view.
     */
    void viewProjectDetails(int projectId) const;

    /**
     * @brief Updates a project's information.
     *
     * Modifies the name and description of the project with the given ID.
     *
     * @param projectId ID of the project to update.
     * @param name New name for the project.
     * @param description New description for the project.
     */
    void updateProject(int projectId, std::string name, std::string description);
    /**
     * @brief Deletes a project.
     *
     * Removes the project with the given ID from the system, if it exists and has no tasks assigned.
     *
     * @param projectId ID of the project to delete.
     */
    void deleteProject(int projectId); // NOTE: must block if project has tasks (user story)
    
    


    /**
     * @brief Creates a task inside a specific project.
     *
     * Adds a new task to the target project using the provided task data.
     *
     * @param projectId Unique ID of the project that will own the task.
     * @param title Title of the task.
     * @param description Description of the task.
     * @param priority Priority level of the task.
     * @param dueDate Optional due date of the task.
     * @param status Initial status of the task.
     */
    void createTask(int projectId,
                    std::string title,
                    std::string description,
                    TaskPriority priority,
                    std::optional<std::chrono::sys_days> dueDate,
                    TaskStatus status /* user-story alignment */);

    /**
     * @brief Displays all tasks belonging to a project.
     *
     * @param projectId Unique ID of the project whose tasks are displayed.
     */
    void listTasks(int projectId) const;

    /**
     * @brief Displays detailed information about a specific task.
     *
     * @param projectId Unique ID of the project containing the task.
     * @param taskId Unique ID of the task to view.
     */
    void viewTaskDetails(int projectId, int taskId) const;

    /**
     * @brief Updates a task's information.
     *
     * The exact editable fields are to be defined by the implementation.
     *
     * @param projectId Unique ID of the project containing the task.
     * @param taskId Unique ID of the task to update.
     */
    void updateTask(int projectId, int taskId);

    /**
     * @brief Deletes a task from a project.
     *
     * @param projectId Unique ID of the project containing the task.
     * @param taskId Unique ID of the task to delete.
     */
    void deleteTask(int projectId, int taskId);

    /**
     * @brief Changes the status of a task.
     *
     * @param projectId Unique ID of the project containing the task.
     * @param taskId Unique ID of the task to update.
     * @param newStatus New status to assign to the task.
     */
    void changeTaskStatus(int projectId, int taskId, TaskStatus newStatus);

    /**
     * @brief Creates a new user.
     *
     * @param name Name of the user.
     * @param email Email address of the user.
     */
    void createUser(std::string name, std::string email);

    /**
     * @brief Displays all users in the system.
     */
    void listUsers() const;

    /**
     * @brief Updates a user's name and email.
     *
     * @param userId Unique ID of the user to update.
     * @param name New user name.
     * @param email New user email.
     */
    void updateUser(int userId, std::string name, std::string email);

    /**
    * @brief Deletes a user from the system.
    *
    * This operation should handle any tasks currently assigned to the user
    * according to the system's policy (e.g., auto-unassign).
    *
    * @param userId Unique ID of the user to delete.
    */
    void deleteUser(int userId); // NOTE: decide policy for assigned tasks (recommended: auto-unassign)

    /**
     * @brief Assigns a task to a user.
     *
     * @param projectId Unique ID of the project containing the task.
     * @param taskId Unique ID of the task to assign.
     * @param userId Unique ID of the user receiving the task.
     */
    void assignTask(int projectId, int taskId, int userId);

    /**
     * @brief Unassigns a task from a user.
     *
     * @param projectId Unique ID of the project containing the task.
     * @param taskId Unique ID of the task to unassign.
     */
    void unassignTask(int projectId, int taskId);

    /**
     * @brief Displays all tasks assigned to a specific user.
     *
     * @param userId Unique ID of the user whose tasks are displayed.
     */
    void viewTasksByUser(int userId) const;

    /**
     * @brief Filters tasks according to a selected criterion.
     *
     * The exact filtering criterion is to be defined by the implementation.
     */
    void filterTasks();

    /**
     * @brief Sorts tasks according to a selected criterion.
     *
     * The exact sorting criterion is to be defined by the implementation.
     */
    void sortTasks();
    
    /**
     * @brief Displays every activity log entry in the system.
     */
    void viewActivityLogAll() const;

    /**
     * @brief Displays activity log entries related to a specific task.
     *
     * @param taskId Unique ID of the task whose activity log entries are displayed.
     */
    void viewActivityLogForTask(int taskId) const;

    /**
     * @brief Generates and displays a summary report for the system.
     *
     * The report may include statistics such as total projects, total tasks,
     * task counts by status, assigned tasks, and overdue tasks.
     */
    void generateSummaryReport() const;

private:
    /** Manages all projects stored in the system. */
    ProjectManager projectManager_;

    /** Manages all users stored in the system. */
    UserManager userManager_;

    /** Stores the activity history of task-related operations. */ 
    ActivityLog activityLog_;
   
    /** Generates summary reports based on current system data. */
    ReportService reportService_;
};

#endif