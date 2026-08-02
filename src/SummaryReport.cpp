/**
 * @file SummaryReport.cpp
 * @brief Implements the SummaryReport class.
 *
 * This source file contains the implementation of the SummaryReport class,
 * which stores aggregated statistics about projects and tasks in the
 * task management system.
 *
 * It provides getter and setter methods for report data and defines the
 * formatting logic used to generate a human-readable textual summary
 * of project counts, task counts, overdue tasks, and task distributions
 * by status and assigned user.
 *
 * @author Abdullah
 */

#include "SummaryReport.h"
#include <sstream> // Abdulla
#include <string>

// Abdullah
namespace
{
    /**
     * @brief Converts a TaskStatus enum value to a readable string.
     *
     * This helper function is used internally by SummaryReport to
     * display task status values when generating the summary report.
     *
     * @param status The task status to convert.
     * @return The string representation of the status.
     */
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
}

// Abdullah
/**
 * @brief Constructs an empty SummaryReport object.
 *
 * Initializes all report counters and containers to their default
 * values so the report starts with zero projects, zero tasks,
 * and empty task distribution maps.
 */
SummaryReport::SummaryReport()
    : totalProjects(0),
      totalTasks(0),
      tasksByStatus(),
      tasksByUser(),
      overdueTasks(0)
{
}

// Abdullah
/**
 * @brief Returns the total number of projects in the report.
 *
 * @return The total project count.
 */
int SummaryReport::getTotalProjects() const
{
    return totalProjects;
}

// Abdullah
/**
 * @brief Returns the total number of tasks in the report.
 *
 * @return The total task count.
 */
int SummaryReport::getTotalTasks() const
{
    return totalTasks;
}

// Abdullah
/**
 * @brief Returns the number of tasks grouped by status.
 *
 * @return A map from task status to task count.
 */
std::map<TaskStatus, int> SummaryReport::getTasksByStatus() const
{
    return tasksByStatus;
}

// Abdullah
/**
 * @brief Returns the number of tasks grouped by assigned user.
 *
 * @return A map from user ID to assigned task count.
 */
std::map<int, int> SummaryReport::getTasksByUser() const
{
    return tasksByUser;
}

// Abdullah
/**
 * @brief Returns the total number of overdue tasks.
 *
 * @return The overdue task count.
 */

int SummaryReport::getOverdueTasks() const
{
    return overdueTasks;
}

// Abdullah
/**
 * @brief Sets the total number of projects in the report.
 *
 * @param total The project count to store.
 */
void SummaryReport::setTotalProjects(int total)
{
    totalProjects = total;
}

// Abdullah
/**
 * @brief Sets the total number of tasks in the report.
 *
 * @param total The task count to store.
 */
void SummaryReport::setTotalTasks(int total)
{
    totalTasks = total;
}

// Abdullah
/**
 * @brief Sets the mapping of task counts by status.
 *
 * Replaces the current status distribution with the provided map.
 *
 * @param statusMap A map from task status to task count.
 */
void SummaryReport::setTasksByStatus(std::map<TaskStatus, int> statusMap)
{
    tasksByStatus = std::move(statusMap);
}

// Abdullah
/**
 * @brief Sets the mapping of task counts by user.
 *
 * Replaces the current user assignment distribution with the provided map.
 *
 * @param userMap A map from user ID to assigned task count.
 */
void SummaryReport::setTasksByUser(std::map<int, int> userMap)
{
    tasksByUser = std::move(userMap);
}

// Abdullah
/**
 * @brief Sets the total number of overdue tasks.
 *
 * @param total The overdue task count to store.
 */
void SummaryReport::setOverdueTasks(int total)
{
    overdueTasks = total;
}

// Abdullah
/**
 * @brief Builds a formatted textual summary report.
 *
 * Produces a multi-line string containing the total number of projects,
 * total number of tasks, overdue task count, task counts by status,
 * and task counts by assigned user.
 *
 * If no task-status data or user-assignment data is available, the
 * corresponding section displays "None".
 *
 * @return A formatted string representation of the summary report.
 */
std::string SummaryReport::toString() const
{
    std::ostringstream out;

    out << "=========== Summary Report ===========\n";
    out << "Total Projects: " << totalProjects << "\n";
    out << "Total Tasks: " << totalTasks << "\n";
    out << "Overdue Tasks: " << overdueTasks << "\n";

    out << "\nTasks By Status:\n";
    if (tasksByStatus.empty())
    {
        out << "  None\n";
    }
    else
    {
        for (const auto& entry : tasksByStatus)
        {
            out << "  " << taskStatusToString(entry.first)
                << ": " << entry.second << "\n";
        }
    }

    out << "\nTasks By User:\n";
    if (tasksByUser.empty())
    {
        out << "  None\n";
    }
    else
    {
        for (const auto& entry : tasksByUser)
        {
            out << "  User ID " << entry.first
                << ": " << entry.second << "\n";
        }
    }

    out << "======================================\n";
    return out.str();
}