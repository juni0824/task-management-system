// include/ProjectManager.h
#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H

#include "Project.h"
#include <memory>
#include <string>
#include <vector>

/**
 * @file ProjectManager.h
 * @brief Declares the ProjectManager class.
 *
 * The ProjectManager class is responsible for creating, storing,
 * updating, deleting, and retrieving Project objects within the system.
 */

/**
 * @class ProjectManager
 * @brief Manages all projects in the system.
 *
 * ProjectManager owns all Project objects using std::unique_ptr and
 * provides operations for creating, updating, deleting, and searching
 * projects.
 *
 * This class acts as the central storage and management component for
 * projects and is typically used by the TaskManagementSystem controller.
 */

class ProjectManager
{
public:

    /**
     * @brief Constructs a ProjectManager object.
     *
     * Initializes the internal storage and prepares the manager to
     * generate unique project IDs.
     */
    ProjectManager();

    /**
     * @brief Creates a new project.
     *
     * @param name Project name.
     * @param description Project description.
     * @return Reference to the created project.
     */
    Project& createProject(std::string name, std::string description);

    /**
     * @brief Creates a new project with a specified ID.
     *
     * @param projectId Unique identifier for the project.
     * @param name Project name.
     * @param description Project description.
     * @return Reference to the created project.
     */
    Project& createProjectWithId(int projectId, std::string name, std::string description);

    /**
     * @brief Deletes a project.
     *
     * @param projectId Unique identifier for the project.
     * @return True if the project was deleted, false otherwise.
     */
    bool deleteProject(int projectId);

    /**
     * @brief Updates a project.
     *
     * @param projectId Unique identifier for the project.
     * @param name New project name.
     * @param description New project description.
     * @return True if the project was updated, false otherwise.
     */
    bool updateProject(int projectId, std::string name, std::string description);

    /**
     * @brief Finds a project by its ID.
     *
     * @param projectId Unique identifier for the project.
     * @return Pointer to the found project, or nullptr if not found.
     */
    Project* findProjectById(int projectId);

    /**
     * @brief Finds a project by its ID (const version).
     *
     * @param projectId Unique identifier for the project.
     * @return Pointer to the found project, or nullptr if not found.
     */
    const Project* findProjectById(int projectId) const;

    /**
     * @brief Retrieves all projects.
     *
     * @return Vector of pointers to all projects.
     */
    std::vector<const Project*> getAllProjects() const;

private:
    /** Container storing all projects owned by the manager. */
    std::vector<std::unique_ptr<Project>> projects_;

    /** Next project ID to assign for new projects. */
    int nextProjectId_;
};

#endif