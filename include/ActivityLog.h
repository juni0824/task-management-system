#ifndef ACTIVITYLOG_H
#define ACTIVITYLOG_H

#include "ActivityLogEntry.h"
#include "TaskTypes.h"
#include <optional>
#include <string>
#include <vector>

/**
 * @file ActivityLog.h
 * @brief Declares the ActivityLog class.
 *
 * The ActivityLog class records and stores task-related events
 * such as creation, deletion, status changes, assignment changes,
 * and task edits.
 */

/**
 * @class ActivityLog
 * @brief Stores and manages activity log entries for the system.
 *
 * ActivityLog is owned by the TaskManagementSystem and acts as the
 * central place for recording task-related actions. It stores
 * ActivityLogEntry objects in chronological order and provides
 * operations for querying the full history or the history of a
 * specific task.
 */
class ActivityLog
{
public:

    /**
     * @brief Constructs an ActivityLog object.
     *
     * Initializes the log storage and prepares entry ID generation.
     */
    ActivityLog();

    /**
     * @brief Records a task creation event.
     *
     * @param projectId ID of the project to which the task belongs.
     * @param taskId ID of the created task.
     * @param msg Message describing the event.
     */
    void recordTaskCreated(int projectId, int taskId, std::string msg);

    /**
     * @brief Records a task deletion event.
     *
     * @param projectId ID of the project to which the task belonged.
     * @param taskId ID of the deleted task.
     * @param msg Message describing the event.
     */
    void recordTaskDeleted(int projectId, int taskId, std::string msg);

    /**
     * @brief Records a task status change event.
     *
     * @param taskId ID of the task whose status changed.
     * @param oldStatus Previous status of the task.
     * @param newStatus New status of the task.
     */
    void recordStatusChanged(int taskId, TaskStatus oldStatus, TaskStatus newStatus);

    /**
     * @brief Records a task assignment change event.
     *
     * @param taskId ID of the task whose assignment changed.
     * @param oldUserId Optional ID of the previous assignee.
     * @param newUserId Optional ID of the new assignee.
     */
    void recordAssignmentChanged(int taskId,
                                 std::optional<int> oldUserId,
                                 std::optional<int> newUserId);

    /**
     * @brief Records a task edit event.
     *
     * @param taskId ID of the task that was edited.
     * @param msg Message describing the edit.
     */
    void recordTaskEdited(int taskId, std::string msg);

    /**
     * @brief Retrieves all activity log entries.
     *
     * @return A vector containing all log entries.
     */
    std::vector<ActivityLogEntry> getAllEntries() const;

    /**
     * @brief Retrieves activity log entries for a specific task.
     *
     * @param taskId ID of the task for which to retrieve log entries.
     * @return A vector containing log entries related to the specified task.
     */
    std::vector<ActivityLogEntry> getEntriesForTask(int taskId) const;

private:

    /**
     * @brief Adds a new entry to the activity log.
     *
     * @param message Message describing the event.
     * @param taskId Optional ID of the related task.
     * @param projectId Optional ID of the related project.
     */
    void addEntry(std::string message,
                  std::optional<int> taskId,
                  std::optional<int> projectId);

    /** Container storing all activity log entries. */
    std::vector<ActivityLogEntry> entries_;

    /** Next ID to assign to a new log entry. */
    int nextEntryId_;
};

#endif