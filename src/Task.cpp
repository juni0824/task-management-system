/**
 * @file Task.cpp
 * @brief Implements the Task class.
 *
 * This file contains the implementation of the Task class defined in
 * Task.h. A Task represents a unit of work within a project and stores
 * its title, description, status, priority, optional due date, and
 * optional assigned user ID.
 */

#include "Task.h"
#include <utility>

/**
 * @brief Constructs a Task object.
 *
 * Initializes the task with its identifier, title, description,
 * status, priority, and optional due date. The task is initially
 * unassigned.
 *
 * @param id Unique identifier of the task.
 * @param title Title of the task.
 * @param description Description of the task.
 * @param status Initial task status.
 * @param priority Task priority level.
 * @param dueDate Optional due date of the task.
 */
Task::Task(int id,
           std::string title,
           std::string description,
           TaskStatus status,
           TaskPriority priority,
           DueDate dueDate)
    : id_(id),
      title_(std::move(title)),
      description_(std::move(description)),
      status_(status),
      priority_(priority),
      dueDate_(dueDate),
      assigneeUserId_(std::nullopt)
{
}

/**
 * @brief Returns the task ID.
 *
 * @return Unique identifier of the task.
 */
int Task::getId() const
{
    return id_;
}

/**
 * @brief Returns the task title.
 *
 * @return Title of the task.
 */
const std::string& Task::getTitle() const
{
    return title_;
}

/**
 * @brief Returns the task description.
 *
 * @return Description of the task.
 */
const std::string& Task::getDescription() const
{
    return description_;
}

/**
 * @brief Returns the task status.
 *
 * @return Current task status.
 */
TaskStatus Task::getStatus() const
{
    return status_;
}

/**
 * @brief Returns the task priority.
 *
 * @return Current task priority.
 */
TaskPriority Task::getPriority() const
{
    return priority_;
}

/**
 * @brief Returns the task due date.
 *
 * @return Optional due date of the task.
 */
Task::DueDate Task::getDueDate() const
{
    return dueDate_;
}

/**
 * @brief Returns the assigned user ID.
 *
 * @return Optional user ID of the assigned user.
 */
std::optional<int> Task::getAssigneeUserId() const
{
    return assigneeUserId_;
}

/**
 * @brief Sets the task title.
 *
 * @param title New title for the task.
 */
void Task::setTitle(std::string title)
{
    title_ = std::move(title);
}

/**
 * @brief Sets the task description.
 *
 * @param description New description for the task.
 */
void Task::setDescription(std::string description)
{
    description_ = std::move(description);
}

/**
 * @brief Sets the task status.
 *
 * @param status New status for the task.
 */
void Task::setStatus(TaskStatus status)
{
    status_ = status;
}

/**
 * @brief Sets the task priority.
 *
 * @param priority New priority level for the task.
 */
void Task::setPriority(TaskPriority priority)
{
    priority_ = priority;
}

/**
 * @brief Sets the task due date.
 *
 * @param dueDate New due date for the task.
 */
void Task::setDueDate(DueDate dueDate)
{
    dueDate_ = dueDate;
}

/**
 * @brief Assigns the task to a user.
 *
 * @param userId ID of the user to assign.
 */
void Task::assignToUser(int userId)
{
    assigneeUserId_ = userId;
}

/**
 * @brief Removes the assigned user from the task.
 *
 * After calling this function, the task will have no assigned user.
 */
void Task::unassign()
{
    assigneeUserId_ = std::nullopt;
}