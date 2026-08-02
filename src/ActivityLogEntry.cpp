/**
 * @file ActivityLogEntry.cpp
 * @brief Implements the ActivityLogEntry class.
 *
 * This file defines the implementation of ActivityLogEntry, which
 * represents a single entry in the system activity log. Each entry
 * stores a unique identifier, timestamp, descriptive message,
 * and optional references to related tasks and projects.
 *
 * @author Abdullah
 */

#include "ActivityLogEntry.h"
#include <utility>


/**
 * @brief Constructs a new ActivityLogEntry object.
 *
 * Initializes a log entry containing a unique identifier, timestamp,
 * descriptive message, and optional references to the related task
 * and project.
 *
 * @param id Unique identifier for the log entry.
 * @param timestamp Time when the activity occurred.
 * @param message Description of the activity that occurred.
 * @param taskId Optional ID of the task associated with the activity.
 * @param projectId Optional ID of the project associated with the activity.
 */
ActivityLogEntry::ActivityLogEntry(int id,
                                   std::chrono::system_clock::time_point timestamp,
                                   std::string message,
                                   std::optional<int> taskId,
                                   std::optional<int> projectId)
    : id_(id),
      timestamp_(timestamp),
      message_(std::move(message)),
      taskId_(taskId),
      projectId_(projectId)
{
}


/**
 * @brief Returns the unique identifier of the log entry.
 *
 * @return The log entry ID.
 */
int ActivityLogEntry::getId() const
{
    return id_;
}


/**
 * @brief Returns the timestamp of the activity.
 *
 * @return The time when the activity occurred.
 */
std::chrono::system_clock::time_point ActivityLogEntry::getTimestamp() const
{
    return timestamp_;
}


/**
 * @brief Returns the message describing the activity.
 *
 * @return A reference to the log entry message.
 */
const std::string& ActivityLogEntry::getMessage() const
{
    return message_;
}


/**
 * @brief Returns the associated task ID if present.
 *
 * @return An optional task ID related to the activity.
 */
std::optional<int> ActivityLogEntry::getTaskId() const
{
    return taskId_;
}


/**
 * @brief Returns the associated project ID if present.
 *
 * @return An optional project ID related to the activity.
 */
std::optional<int> ActivityLogEntry::getProjectId() const
{
    return projectId_;
}