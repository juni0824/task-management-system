/**
 * @file ProjectManager.cpp
 * @brief Implements the ProjectManager class.
 *
 * This file contains the implementation of the ProjectManager class
 * defined in ProjectManager.h. ProjectManager owns and manages the
 * collection of Project objects in the system, including creation,
 * deletion, updating, lookup, and listing operations.
 */

#include "ProjectManager.h"
#include <algorithm> // std::remove_if
#include <utility>   // std::move

/**
 * @brief Constructs a ProjectManager object.
 *
 * Initializes the internal project collection and prepares
 * project ID tracking.
 */
ProjectManager::ProjectManager()
    : projects_(),
      nextProjectId_(1)
{
}

/**
 * @brief Creates a new project and assigns it the smallest available ID.
 *
 * This method searches for the smallest unused positive project ID
 * so that IDs from deleted projects can be reused. For example,
 * if a project with ID 1 is deleted and projects 2 and 3 remain,
 * the next created project will receive ID 1.
 *
 * The project is created on the heap using std::unique_ptr and
 * ownership is transferred to the ProjectManager's internal container.
 *
 * @param name The name of the project.
 * @param description The description of the project.
 * @return Reference to the newly created project.
 */
Project& ProjectManager::createProject(std::string name, std::string description)
{
    int newId = 1;
    while (findProjectById(newId) != nullptr)
    {
        ++newId;
    }

    auto p = std::make_unique<Project>(
        newId,
        std::move(name),
        std::move(description)
    );

    projects_.push_back(std::move(p));
    nextProjectId_ = newId + 1;

    return *projects_.back();
}

/**
 * @brief Creates a new project with an explicit ID.
 *
 * This function is mainly used when reconstructing projects from
 * saved persistent data during loading.
 *
 * @param projectId Explicit ID to assign to the project.
 * @param name The name of the project.
 * @param description The description of the project.
 * @return Reference to the newly created project.
 */
Project& ProjectManager::createProjectWithId(int projectId, std::string name, std::string description)
{
    auto project = std::make_unique<Project>(projectId, std::move(name), std::move(description));
    projects_.push_back(std::move(project));

    if (projectId >= nextProjectId_)
    {
        nextProjectId_ = projectId + 1;
    }

    return *projects_.back();
}

/**
 * @brief Deletes a project by its ID.
 *
 * Searches the internal collection and removes the matching project
 * if it exists.
 *
 * @param projectId Unique identifier of the project to delete.
 * @return True if the project was deleted, false otherwise.
 */
bool ProjectManager::deleteProject(int projectId)
{
    const auto oldSize = projects_.size();

    projects_.erase(
        std::remove_if(projects_.begin(), projects_.end(),
                       [projectId](const std::unique_ptr<Project>& p) {
                           return p && p->getId() == projectId;
                       }),
        projects_.end());

    return projects_.size() != oldSize;
}

/**
 * @brief Updates an existing project's name and description.
 *
 * @param projectId Unique identifier of the project to update.
 * @param name New project name.
 * @param description New project description.
 * @return True if the project was found and updated, false otherwise.
 */
bool ProjectManager::updateProject(int projectId, std::string name, std::string description)
{
    Project* p = findProjectById(projectId);
    if (!p)
    {
        return false;
    }

    p->setName(std::move(name));
    p->setDescription(std::move(description));
    return true;
}

/**
 * @brief Finds a project by its ID.
 *
 * @param projectId Unique identifier of the project.
 * @return Pointer to the found project, or nullptr if not found.
 */
Project* ProjectManager::findProjectById(int projectId)
{
    for (auto& p : projects_)
    {
        if (p && p->getId() == projectId)
        {
            return p.get();
        }
    }
    return nullptr;
}

/**
 * @brief Finds a project by its ID.
 *
 * Const overload for read-only access.
 *
 * @param projectId Unique identifier of the project.
 * @return Pointer to the found project, or nullptr if not found.
 */
const Project* ProjectManager::findProjectById(int projectId) const
{
    for (const auto& p : projects_)
    {
        if (p && p->getId() == projectId)
        {
            return p.get();
        }
    }
    return nullptr;
}

/**
 * @brief Retrieves all projects managed by the system.
 *
 * Returns a vector of non-owning pointers to the stored projects.
 *
 * @return Vector of pointers to all projects.
 */
std::vector<const Project*> ProjectManager::getAllProjects() const
{
    std::vector<const Project*> result;
    result.reserve(projects_.size());

    for (const auto& p : projects_)
    {
        if (p)
        {
            result.push_back(p.get());
        }
    }
    return result;
}