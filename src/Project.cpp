/**
 * @file Project.cpp
 * @brief Implements the Project class.
 *
 * This file contains the implementation of the Project class defined in
 * Project.h. A Project owns and manages a collection of Task objects
 * using std::unique_ptr to enforce ownership.
 *
 * The class provides functionality for:
 * - creating tasks
 * - deleting tasks
 * - searching tasks by ID
 * - listing tasks
 * - maintaining unique task IDs within a project
 */

#include "Project.h"
#include <algorithm> // std::remove_if
#include <utility>   // std::move

/**
 * @brief Constructs a Project object.
 *
 * Initializes the project with its unique identifier, name,
 * and description. Also prepares the internal task collection
 * and starts task ID generation from 1.
 *
 * @param id Unique identifier of the project.
 * @param name Name of the project.
 * @param description Description of the project.
 */
Project::Project(int id, std::string name, std::string description)
    : id_(id),
      name_(std::move(name)),
      description_(std::move(description)),
      tasks_(),
      nextTaskId_(1)
{
}

/**
 * @brief Returns the project ID.
 *
 * @return Unique identifier of the project.
 */
int Project::getId() const
{
    return id_;
}

/**
 * @brief Returns the project name.
 *
 * @return Name of the project.
 */
const std::string& Project::getName() const
{
    return name_;
}

/**
 * @brief Returns the project description.
 *
 * @return Description of the project.
 */
const std::string& Project::getDescription() const
{
    return description_;
}

/**
 * @brief Updates the project name.
 *
 * @param name New name to assign to the project.
 */
void Project::setName(std::string name)
{
    name_ = std::move(name);
}

/**
 * @brief Updates the project description.
 *
 * @param description New description to assign to the project.
 */
void Project::setDescription(std::string description)
{
    description_ = std::move(description);
}

/**
 * @brief Creates a new task in the project.
 *
 * Constructs a new Task object, assigns it the next available
 * task ID within this project, stores it in the owned task
 * collection, and returns a reference to the created task.
 *
 * @param title Title of the task.
 * @param description Description of the task.
 * @param status Initial status of the task.
 * @param priority Priority level of the task.
 * @param dueDate Optional due date of the task.
 * @return Reference to the newly created task.
 */
Task& Project::createTask(std::string title,
                          std::string description,
                          TaskStatus status,
                          TaskPriority priority,
                          Task::DueDate dueDate)
{
    auto task = std::make_unique<Task>(nextTaskId_,
                                       std::move(title),
                                       std::move(description),
                                       status,
                                       priority,
                                       dueDate);

    ++nextTaskId_;
    tasks_.push_back(std::move(task));
    return *tasks_.back();
}

/**
 * @brief Creates a task with an explicit ID.
 *
 * This function is mainly used when reconstructing tasks from
 * saved data. It stores the task in the project and updates
 * the next task ID if necessary to preserve unique future IDs.
 *
 * @param taskId Explicit task ID to assign.
 * @param title Title of the task.
 * @param description Description of the task.
 * @param status Initial status of the task.
 * @param priority Priority level of the task.
 * @param dueDate Optional due date of the task.
 * @return Reference to the newly created task.
 */
Task& Project::createTaskWithId(int taskId,
                                std::string title,
                                std::string description,
                                TaskStatus status,
                                TaskPriority priority,
                                Task::DueDate dueDate)
{
    auto task = std::make_unique<Task>(taskId,
                                       std::move(title),
                                       std::move(description),
                                       status,
                                       priority,
                                       dueDate);

    tasks_.push_back(std::move(task));

    if (taskId >= nextTaskId_)
    {
        nextTaskId_ = taskId + 1;
    }

    return *tasks_.back();
}

/**
 * @brief Deletes a task from the project.
 *
 * Searches for the task with the given ID and removes it from
 * the owned task collection if found.
 *
 * @param taskId Unique identifier of the task to delete.
 * @return True if the task was found and deleted, false otherwise.
 */
bool Project::deleteTask(int taskId)
{
    const auto oldSize = tasks_.size();

    tasks_.erase(
        std::remove_if(tasks_.begin(), tasks_.end(),
                       [taskId](const std::unique_ptr<Task>& t) {
                           return t && t->getId() == taskId;
                       }),
        tasks_.end());

    return tasks_.size() != oldSize;
}

/**
 * @brief Finds a task by its ID.
 *
 * Searches the project's task collection and returns a pointer
 * to the matching task if found.
 *
 * @param taskId Unique identifier of the task to locate.
 * @return Pointer to the task if found, otherwise nullptr.
 */
Task* Project::findTaskById(int taskId)
{
    for (auto& t : tasks_)
    {
        if (t && t->getId() == taskId)
        {
            return t.get();
        }
    }
    return nullptr;
}

/**
 * @brief Finds a task by its ID.
 *
 * Const overload for read-only access to the project's tasks.
 *
 * @param taskId Unique identifier of the task to locate.
 * @return Pointer to the task if found, otherwise nullptr.
 */
const Task* Project::findTaskById(int taskId) const
{
    for (const auto& t : tasks_)
    {
        if (t && t->getId() == taskId)
        {
            return t.get();
        }
    }
    return nullptr;
}

/**
 * @brief Returns all tasks in the project.
 *
 * Builds and returns a vector of non-owning pointers to the
 * tasks currently stored in the project.
 *
 * @return Vector of pointers to all tasks in the project.
 */
std::vector<const Task*> Project::listTasks() const
{
    std::vector<const Task*> result;
    result.reserve(tasks_.size());

    for (const auto& t : tasks_)
    {
        result.push_back(t.get());
    }
    return result;
}

/**
 * @brief Checks whether the project contains any tasks.
 *
 * @return True if the project has at least one task, false otherwise.
 */
bool Project::hasTasks() const
{
    return !tasks_.empty();
}