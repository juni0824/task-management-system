#ifndef TASKTYPES_H
#define TASKTYPES_H

/**
 * @file TaskTypes.h
 * @brief Defines enumerations used for task status and priority.
 *
 * This file provides shared enumeration types that model the
 * lifecycle state and priority level of tasks in the system.
 *
 * These enums are used primarily by the Task class and are referenced
 * across multiple components such as Project, ActivityLog, and
 * ReportService to ensure consistent representation of task state.
 */

/**
 * @enum TaskStatus
 * @brief Represents the current lifecycle state of a task.
 *
 * TaskStatus models the progression of a task from creation to completion.
 * It is used throughout the system to track and update task state.
 */
enum class TaskStatus
{
    ToDo,       ///< Task is created but not yet started.
    InProgress, ///< Task is currently being worked on.
    Done        ///< Task is completed.
};

/**
 * @enum TaskPriority
 * @brief Represents the importance level of a task.
 *
 * TaskPriority indicates how urgent or important a task is,
 * allowing tasks to be prioritized during filtering, sorting,
 * and reporting operations.
 */
enum class TaskPriority
{
    Low,    ///< Task has low importance.
    Medium, ///< Task has medium importance.
    High    ///< Task has high importance.
};

#endif