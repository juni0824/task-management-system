// include/Project.h
#ifndef PROJECT_H
#define PROJECT_H

#include "Task.h"
#include "TaskTypes.h"
#include <memory>
#include <optional>
#include <string>
#include <vector>

/**
 * @file Project.h
 * @brief Declares the Project class.
 *
 * The Project class represents a single project in the task management
 * system. A project owns its tasks and provides operations for creating,
 * deleting, finding, and listing them.
 */

/**
 * @class Project
 * @brief Represents a project that owns and manages a collection of tasks.
 *
 * A Project is a domain entity identified by a unique ID, a name, and a
 * description. It owns its tasks through composition using
 * std::unique_ptr<Task>.
 */

class Project
{
public:

    /** Alias for the task due date type. */
    using DueDate = Task::DueDate;

    /**
     * @brief Constructs a Project object.
     *
     * @param id Unique identifier of the project.
     * @param name Name of the project.
     * @param description Description of the project.
     */
    Project(int id, std::string name, std::string description);

    /**
     * @brief Returns the project ID.
     *
     * @return Unique identifier of the project.
     */
    int getId() const;

    /**
     * @brief Returns the project name.
     *
     * @return Name of the project.
     */
    const std::string& getName() const;

    /**
     * @brief Returns the project description.
     *
     * @return Description of the project.
     */
    const std::string& getDescription() const;

    /**
     * @brief Updates the project name.
     *
     * @param name New name of the project.
     */
    void setName(std::string name);

    /**
     * @brief Updates the project description.
     *
     * @param description New description of the project.
     */
    void setDescription(std::string description);

    /**
     * @brief Creates a new task in this project.
     *
     * A unique task ID is assigned automatically within the project.
     *
     * @param title Title of the task.
     * @param description Description of the task.
     * @param status Initial status of the task.
     * @param priority Priority level of the task.
     * @param dueDate Optional due date of the task.
     * @return Reference to the newly created task.
     */
    Task& createTask(std::string title,
                     std::string description,
                     TaskStatus status,
                     TaskPriority priority,
                     Task::DueDate dueDate); // Task::DueDate dueDate); updated in source file too
    
    /**
     * @brief Creates a task with an explicit ID.
     *
     * This function is mainly useful when reconstructing project data
     * from persistent storage during loading.
     *
     * @param taskId Explicit task ID to assign.
     * @param title Title of the task.
     * @param description Description of the task.
     * @param status Initial status of the task.
     * @param priority Priority level of the task.
     * @param dueDate Optional due date of the task.
     * @return Reference to the newly created task.
     */
    Task& createTaskWithId(int taskId,
                       std::string title,
                       std::string description,
                       TaskStatus status,
                       TaskPriority priority,
                       Task::DueDate dueDate);

    /**
     * @brief Deletes a task from the project.
     *
     * @param taskId Unique ID of the task to delete.
     * @return True if the task was found and deleted, otherwise false.
     */
    bool deleteTask(int taskId);

    /**
     * @brief Finds a task by its ID.
     *
     * @param taskId Unique ID of the task to locate.
     * @return Pointer to the task if found, otherwise nullptr.
     */
    Task* findTaskById(int taskId);

    /**
     * @brief Finds a task by its ID.
     *
     * Const overload for read-only access.
     *
     * @param taskId Unique ID of the task to locate.
     * @return Pointer to the task if found, otherwise nullptr.
     */
    const Task* findTaskById(int taskId) const;

    /**
     * @brief Returns all tasks in the project.
     *
     * The returned pointers are non-owning views of the tasks stored
     * internally by the project.
     *
     * @return Vector of pointers to the project's tasks.
     */
    std::vector<const Task*> listTasks() const;

    /**
     * @brief Checks whether the project currently contains any tasks.
     *
     * @return True if the project has at least one task, otherwise false.
     */
    bool hasTasks() const; // Used by TMS to block deleteProject if tasks exist

private:
    /** Unique identifier of the project. */
    int id_;

    /** Name of the project. */
    std::string name_;

    /** Description of the project. */
    std::string description_;
    
    /** Collection of tasks owned by the project. */
    std::vector<std::unique_ptr<Task>> tasks_; 

    /** Next task ID to assign within this project. */
    int nextTaskId_; 
};

#endif