/**
 * @file ReportService.cpp
 * @brief Implements the ReportService class.
 *
 * This file contains the implementation of the ReportService class
 * defined in ReportService.h. ReportService is responsible for
 * computing summary statistics from project and user data and
 * returning them as a SummaryReport object.
 */

#include "ReportService.h"
#include <map>

// Abdullah

/**
 * @brief Generates a summary report from the current project and user data.
 *
 * Computes aggregate statistics for the task management system by scanning
 * all provided projects and their tasks. The generated report includes:
 * - total number of projects
 * - total number of tasks
 * - number of overdue tasks
 * - number of tasks grouped by status
 * - number of tasks grouped by assigned user
 *
 * The function initializes task counts for all provided users, then updates
 * those counts based on task assignments found while iterating through all
 * projects and tasks. A task is considered overdue if it has a due date,
 * is not marked as done, and its due date is earlier than the given date.
 *
 * @param projects The list of projects to include in the summary.
 * @param users The list of users whose task counts should be tracked.
 * @param today The current date used to determine whether tasks are overdue.
 * @return A SummaryReport object containing the computed summary statistics.
 */
SummaryReport ReportService::generateSummary(const std::vector<const Project*>& projects,
                                             const std::vector<const User*>& users,
                                             std::chrono::sys_days today) const
{
    SummaryReport report;

    int totalProjects = static_cast<int>(projects.size());
    int totalTasks = 0;
    int overdueTasks = 0;

    std::map<TaskStatus, int> tasksByStatus;
    std::map<int, int> tasksByUser;

    for (const User* user : users)
    {
        if (!user) continue;
        tasksByUser[user->getId()] = 0;
    }

    for (const Project* project : projects)
    {
        if (!project) continue;

        const auto tasks = project->listTasks();

        for (const Task* task : tasks)
        {
            if (!task) continue;

            ++totalTasks;
            ++tasksByStatus[task->getStatus()];

            const auto assigneeId = task->getAssigneeUserId();
            if (assigneeId.has_value())
            {
                ++tasksByUser[assigneeId.value()];
            }

            const auto dueDate = task->getDueDate();
            if (dueDate.has_value() &&
                task->getStatus() != TaskStatus::Done &&
                dueDate.value() < today)
            {
                ++overdueTasks;
            }
        }
    }

    report.setTotalProjects(totalProjects);
    report.setTotalTasks(totalTasks);
    report.setTasksByStatus(std::move(tasksByStatus));
    report.setTasksByUser(std::move(tasksByUser));
    report.setOverdueTasks(overdueTasks);

    return report;
}