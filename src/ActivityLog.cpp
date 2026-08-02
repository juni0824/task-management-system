/**
 * @file ActivityLog.cpp
 * @brief Implements the ActivityLog class.
 *
 * This file contains the implementation of the ActivityLog class,
 * which records and manages activity events occurring in the system.
 * Each activity is stored as an ActivityLogEntry containing the
 * timestamp, message, and optional references to tasks and projects.
 *
 * The log records important actions such as task creation, deletion,
 * status changes, assignment updates, and task edits.
 *
 * @author Abdullah
 */

#include "ActivityLog.h"
#include <chrono> // Abdulla 
#include <utility>

// Abdullah 
namespace
{
    std::string taskStatusToString(TaskStatus status)
    {
        switch (status)
        {
            case TaskStatus::ToDo: return "ToDo";
            case TaskStatus::InProgress: return "InProgress";
            case TaskStatus::Done: return "Done";
            default: return "Unknown";
        }
    }

    std::string optionalUserIdToString(std::optional<int> userId)
    {
        if (userId.has_value())
        {
            return std::to_string(userId.value());
        }
        return "None";
    }
}

/**
 * @brief Constructs a new ActivityLog object.
 *
 * Initializes an empty activity log and sets the next
 * log entry ID to 1.
 */
ActivityLog::ActivityLog()
    : entries_(),
      nextEntryId_(1)
{
}

// Abdullah 
/**
 * @brief Records the creation of a task.
 *
 * Adds a log entry describing that a task was created
 * within a specific project.
 *
 * @param projectId ID of the project containing the task.
 * @param taskId ID of the created task.
 * @param msg Description message for the log entry.
 */
void ActivityLog::recordTaskCreated(int projectId, int taskId, std::string msg)
{
    addEntry(std::move(msg), taskId, projectId);
}

// Abdullah 
/**
 * @brief Records the deletion of a task.
 *
 * Adds a log entry describing that a task was removed
 * from a project.
 *
 * @param projectId ID of the project containing the task.
 * @param taskId ID of the deleted task.
 * @param msg Description message for the log entry.
 */
void ActivityLog::recordTaskDeleted(int projectId, int taskId, std::string msg)
{
    addEntry(std::move(msg), taskId, projectId);
}

// Abdullah 
/**
 * @brief Records a task status change.
 *
 * Creates a log entry describing the change of a task's
 * status from one value to another.
 *
 * @param taskId ID of the task whose status changed.
 * @param oldStatus Previous status of the task.
 * @param newStatus New status assigned to the task.
 */
void ActivityLog::recordStatusChanged(int taskId, TaskStatus oldStatus, TaskStatus newStatus)
{
    std::string message = "Task ID " + std::to_string(taskId) +
                          " status changed from " + taskStatusToString(oldStatus) +
                          " to " + taskStatusToString(newStatus);
    addEntry(std::move(message), taskId, std::nullopt);
}

// Abdullah 
/**
 * @brief Records a change in task assignment.
 *
 * Creates a log entry when a task is reassigned
 * from one user to another.
 *
 * @param taskId ID of the task being reassigned.
 * @param oldUserId Previous assigned user ID (if any).
 * @param newUserId New assigned user ID (if any).
 */
void ActivityLog::recordAssignmentChanged(int taskId,
                                          std::optional<int> oldUserId,
                                          std::optional<int> newUserId)
{
    std::string message = "Task assignment changed from user " +
                          optionalUserIdToString(oldUserId) +
                          " to user " +
                          optionalUserIdToString(newUserId);
    addEntry(std::move(message), taskId, std::nullopt);
}

// Abdullah 
/**
 * @brief Records that a task has been edited.
 *
 * Adds a log entry describing modifications made
 * to a task.
 *
 * @param taskId ID of the edited task.
 * @param msg Description of the edit operation.
 */
void ActivityLog::recordTaskEdited(int taskId, std::string msg)
{
    addEntry(std::move(msg), taskId, std::nullopt);
}

// Abdullah 
/**
 * @brief Returns all activity log entries.
 *
 * @return A vector containing all ActivityLogEntry objects.
 */
std::vector<ActivityLogEntry> ActivityLog::getAllEntries() const
{
    return entries_;
}

// Abdullah 
/**
 * @brief Retrieves all log entries associated with a specific task.
 *
 * Filters the activity log and returns entries that reference
 * the specified task ID.
 *
 * @param taskId ID of the task to retrieve log entries for.
 * @return A vector containing all related ActivityLogEntry objects.
 */
std::vector<ActivityLogEntry> ActivityLog::getEntriesForTask(int taskId) const
{
    std::vector<ActivityLogEntry> result;

    for (const ActivityLogEntry& entry : entries_)
    {
        if (entry.getTaskId().has_value() && entry.getTaskId().value() == taskId)
        {
            result.push_back(entry);
        }
    }

    return result;
}

// Abdullah 
/**
 * @brief Adds a new entry to the activity log.
 *
 * Internally creates an ActivityLogEntry with the current
 * timestamp and assigns it a unique ID.
 *
 * @param message Description of the activity.
 * @param taskId Optional related task ID.
 * @param projectId Optional related project ID.
 */
void ActivityLog::addEntry(std::string message,
                           std::optional<int> taskId,
                           std::optional<int> projectId)
{
    entries_.emplace_back(nextEntryId_++,
                          std::chrono::system_clock::now(),
                          std::move(message),
                          taskId,
                          projectId);
}