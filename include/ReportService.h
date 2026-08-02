// include/ReportService.h
#ifndef REPORTSERVICE_H
#define REPORTSERVICE_H

#include "Project.h"
#include "SummaryReport.h"
#include "User.h"
#include <chrono>
#include <vector>

/**
 * @file ReportService.h
 * @brief Declares the ReportService class.
 *
 * This file defines the ReportService class which is responsible for
 * generating system reports based on the current project and user data.
 */

/**
 * @class ReportService
 * @brief Stateless service used to generate summary reports.
 *
 * ReportService analyzes projects, tasks, and users in order to compute
 * high-level statistics such as completed tasks, overdue tasks, and
 * workload distribution. The results are returned as a SummaryReport
 * object.
 *
 * This class does not store state and operates only on the data
 * provided to its functions.
 */

class ReportService
{
public:

    /**
     * @brief Generates a summary report for the system.
     *
     * @param projects Collection of projects to analyze.
     * @param users Collection of users in the system.
     * @param today Current date used for computing overdue tasks.
     *
     * @return A SummaryReport object containing computed statistics.
     */
    SummaryReport generateSummary(const std::vector<const Project*>& projects,
                                  const std::vector<const User*>& users,
                                  std::chrono::sys_days today) const;
};

#endif