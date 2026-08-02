// include/ActivityLogEntry.h
#ifndef ACTIVITYLOGENTRY_H
#define ACTIVITYLOGENTRY_H

#include <chrono>
#include <optional>
#include <string>

/**
 * @file ActivityLogEntry.h
 * @brief Defines the ActivityLogEntry class.
 *
 * This file declares the ActivityLogEntry class which represents a
 * single record of an event occurring in the task management system.
 */

/**
 * @class ActivityLogEntry
 * @brief Represents a single activity log record.
 *
 * ActivityLogEntry stores information about an event such as
 * task creation, deletion, status changes, assignment changes,
 * or task edits.
 *
 * Each entry contains:
 * - a unique log ID
 * - a timestamp indicating when the event occurred
 * - a message describing the event
 * - optional task and project identifiers related to the event
 *
 * Objects of this class are stored by ActivityLog.
 */

class ActivityLogEntry
{
public:

    /**
     * @brief Constructs an ActivityLogEntry.
     *
     * @param id Unique identifier of the log entry.
     * @param timestamp Time when the event occurred.
     * @param message Description of the event.
     * @param taskId Optional ID of the related task.
     * @param projectId Optional ID of the related project.
     */
    ActivityLogEntry(int id,
                     std::chrono::system_clock::time_point timestamp,
                     std::string message,
                     std::optional<int> taskId,
                     std::optional<int> projectId);

    /**
     * @brief Gets the unique identifier of the log entry.
     *
     * @return The unique identifier.
     */
    int getId() const;

    /**
     * @brief Gets the timestamp of the log entry.
     *
     * @return The timestamp.
     */
    std::chrono::system_clock::time_point getTimestamp() const;

    /**
     * @brief Gets the message of the log entry.
     *
     * @return The message.
     */
    const std::string& getMessage() const;

    /**
     * @brief Gets the ID of the related task.
     *
     * @return The task ID or std::nullopt if not applicable.
     */
    std::optional<int> getTaskId() const;
    
    /**
     * @brief Gets the ID of the related project.
     *
     * @return The project ID or std::nullopt if not applicable.
     */
    std::optional<int> getProjectId() const;

private:
    /** Unique identifier of the log entry. */
    int id_;

    /** Timestamp indicating when the event occurred. */
    std::chrono::system_clock::time_point timestamp_;
    
    /** Description of the event. */
    std::string message_;
    
    /** Optional ID of the related task. */
    std::optional<int> taskId_;
    
    /** Optional ID of the related project. */
    std::optional<int> projectId_;
};

#endif