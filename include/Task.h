// include/Task.h
#ifndef TASK_H
#define TASK_H

#include "TaskTypes.h"
#include <chrono>
#include <optional>
#include <string>

/**
 * @file Task.h
 * @brief Declares the Task class.
 *
 * The Task class represents a unit of work within a project.
 * Each task contains information such as title, description,
 * status, priority, due date, and optionally the assigned user.
 */

/**
 * @class Task
 * @brief Represents a single task belonging to a project.
 *
 * A Task is a domain entity owned by a Project. Each task has a unique
 * identifier within its project and stores its current status, priority,
 * optional due date, and optional assigned user ID.
 * 
 * Tasks are owned by the Project class using std::unique_ptr,
 * forming a composition relationship.
 * 
 * Instead of storing a pointer to a User object, the task stores the
 * user ID to avoid ownership cycles between Task and User.
 */

class Task
{
public:
    
    /**
     * @brief Alias for the due date type.
     *
     * Uses std::chrono::sys_days wrapped in std::optional so tasks may
     * optionally have a due date.
     */
    using DueDate = std::optional<std::chrono::sys_days>;

    /**
     * @brief Constructs a Task object.
     *
     * The task ID is assigned by the Project that owns the task.
     *
     * @param id Unique identifier of the task within the project.
     * @param title Title of the task.
     * @param description Description of the task.
     * @param status Initial task status.
     * @param priority Task priority level.
     * @param dueDate Optional due date of the task.
     */
    Task(int id,
         std::string title,
         std::string description,
         TaskStatus status,
         TaskPriority priority,
         Task::DueDate dueDate);

    /**
     * @brief Returns the task ID.
     *
     * @return Unique identifier of the task.
     */
    int getId() const;

    /**
     * @brief Returns the task title.
     *
     * @return Title of the task.
     */
    const std::string& getTitle() const;

    /**
    * @brief Returns the task description.
    *
    * @return Description of the task.
     */
    const std::string& getDescription() const;

    /**
     * @brief Returns the task status.
     *
     * @return Task status (ToDo, InProgress, Done).
     */
    TaskStatus getStatus() const;

    /**
     * @brief Returns the task priority.
     *
     * @return Task priority (Low, Medium, High).
     */
    TaskPriority getPriority() const;

    /**
     * @brief Returns the task due date.
     *
     * @return Optional due date of the task.
     */
    DueDate getDueDate() const;

    /**
     * @brief Returns the assigned user ID, if any.
     *
     * @return Optional user ID of the assigned user.
     */
    std::optional<int> getAssigneeUserId() const;

    /**
     * @brief Sets the task title.
     *
     * @param title New title for the task.
     */
    void setTitle(std::string title);

    /**
    * @brief Sets the task description.
    *
    * @param description New description for the task.
     */
    void setDescription(std::string description);

    /**
     * @brief Sets the task status.
     *
     * @param status New status for the task.
     */
    void setStatus(TaskStatus status);

    /**
     * @brief Sets the task priority.
     *
     * @param priority New priority level for the task.
     */
    void setPriority(TaskPriority priority);

    /**
    * @brief Sets the task due date.
    *
    * @param dueDate New due date for the task.
     */
    void setDueDate(DueDate dueDate);

    /**
     * @brief Assigns the task to a user.
     *
     * @param userId ID of the user to whom the task is assigned.
     */
    void assignToUser(int userId);

    /**
     * @brief Removes the assigned user from the task.
     *
     * After calling this function the task will have no assigned user.
     */
    void unassign();

private:
    /** Unique identifier of the task within its project. */
    int id_;
    
    /** Short title of the task. */
    std::string title_;               
    /** Longer description of the task. */
    std::string description_;         

    /** Current status of the task. */
    TaskStatus status_;
    
    /** Task priority level. */
    TaskPriority priority_;           

    /** Optional due date of the task. */
    DueDate dueDate_;                 
    /** Optional assigned user ID. */
    std::optional<int> assigneeUserId_;
};

#endif