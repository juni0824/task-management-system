#ifndef SUMMARYREPORT_H
#define SUMMARYREPORT_H

/**
 * @file SummaryReport.h
 * @brief Defines the SummaryReport data structure.
 *
 * This file declares the SummaryReport class, which stores aggregated
 * statistics about projects and tasks in the system. A SummaryReport
 * object is produced by ReportService and used by the CLI layer to
 * display system statistics.
 */

#include "TaskTypes.h"
#include <map>
#include <string>


/**
 * @class SummaryReport
 * @brief Data object representing aggregated task statistics.
 *
 * SummaryReport stores computed statistics such as the total number of
 * projects, total tasks, task distribution by status, task distribution
 * by user, and the number of overdue tasks.
 *
 * Objects of this class are produced by ReportService and later
 * displayed by the TaskManagementSystem or CLI interface.
 */
class SummaryReport
{
public:

    /**
     * @brief Constructs an empty SummaryReport.
     */
    SummaryReport();

    /**
     * @brief Returns the total number of projects.
     * @return Total project count.
     */
    int getTotalProjects() const;

    /**
     * @brief Returns the total number of tasks.
     * @return Total task count.
     */
    int getTotalTasks() const;

    /**
     * @brief Returns the task distribution by status.
     * @return Map of task status to number of tasks.
     */
    std::map<TaskStatus, int> getTasksByStatus() const;

    /**
     * @brief Returns the task distribution by user.
     * @return Map of user IDs to the number of tasks assigned.
     */
    std::map<int, int> getTasksByUser() const;

    /**
     * @brief Returns the number of overdue tasks.
     * @return Total overdue task count.
     */
    int getOverdueTasks() const;

    // Abdullah 3-22 all of this setters are new

    /**
     * @brief Sets the total number of projects.
     * @param total Number of projects.
     */
    void setTotalProjects(int total);

    /**
     * @brief Sets the total number of tasks.
     * @param total Number of tasks.
     */
    void setTotalTasks(int total);

    /**
     * @brief Sets the distribution of tasks by status.
     * @param statusMap Map of task status to count.
     */
    void setTasksByStatus(std::map<TaskStatus, int> statusMap);

    /**
     * @brief Sets the distribution of tasks by user.
     * @param userMap Map of user IDs to task counts.
     */
    void setTasksByUser(std::map<int, int> userMap);

    /**
     * @brief Sets the number of overdue tasks.
     * @param total Number of overdue tasks.
     */
    void setOverdueTasks(int total);

    /**
     * @brief Converts the report to a string for CLI display.
     * @return A formatted string representation of the report.
     */
    std::string toString() const;

private:

    /** Total number of projects. */
    int totalProjects;

    /** Total number of tasks. */
    int totalTasks;

    /** Number of tasks grouped by status. */
    std::map<TaskStatus, int> tasksByStatus;

    /** Number of tasks assigned to each user (userId → count). */
    std::map<int, int> tasksByUser;

    /** Number of overdue tasks. */
    int overdueTasks;
};

#endif