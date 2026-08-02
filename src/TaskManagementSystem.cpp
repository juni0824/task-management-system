/**
 * @file TaskManagementSystem.cpp
 * @brief Implements the TaskManagementSystem class.
 *
 * This source file contains the implementation of the command-line interface
 * and high-level workflow for the task and project management system.
 * It coordinates project management, task management, user management,
 * assignment operations, activity log viewing, summary report generation,
 * and persistence operations such as saving and loading system state.
 *
 * The file also defines several internal helper functions inside an anonymous
 * namespace for screen handling, validated input reading, menu printing,
 * formatting support, and control-flow decisions used by the CLI loop.
 *
 * @author Abbas Suwan
 * @author Junaid
 * @author Lloyd
 * @author Abdullah
 * @author Illia
 */
#include "TaskManagementSystem.h"
#include <iostream>
#include <cctype>
#include <iomanip>
#include <limits>
#include <string>
#include <optional>
#include <chrono>
#include <fstream>
#include <sstream>
#include <map>
#include <cstdlib>

namespace
{
    
    /**
     * @brief Clears the terminal screen.
     *
     * Uses the appropriate system command depending on the operating system
     * to clear the console window before displaying a new screen.
     */

    void clearScreen()
    {
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
    }

    /**
     * @brief Waits for the user to press Enter.
     *
     * Displays a pause prompt so the user can read the current output
     * before returning to the next screen.
     */
    void pauseScreen()
    {
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
    }


    /**
     * @brief Reads a full line of text from standard input.
     *
     * Displays the given prompt, then reads an entire line including spaces.
     *
     * @param prompt The message displayed before reading input.
     * @return The full line entered by the user.
     */
    std::string readLine(const std::string& prompt)
    {
        std::cout << prompt;
        std::string s;
        std::getline(std::cin, s);
        return s;
    }

    /**
     * @brief Reads a validated integer from standard input.
     *
     * Repeatedly prompts the user until a valid integer is entered.
     * Invalid input is discarded and the user is prompted again.
     *
     * @param prompt The message displayed before reading input.
     * @return The validated integer entered by the user.
     */
    int readInt(const std::string& prompt)
    {
        while (true)
        {
            std::cout << prompt;

            int value = 0;
            if (std::cin >> value)
            {
                // Consume the leftover newline so future getline() works correctly.
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }

            // If we get here, the input was not an integer (e.g., "abc").
            std::cin.clear(); // clear fail state
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid number. Try again.\n";
        }
    }

    /**
     * @brief Reads an integer or returns std::nullopt if the user enters 0.
     *
     * Displays the given prompt, then reads an integer.
     *
     * @param prompt The message displayed before reading input.
     * @return The integer entered by the user, or std::nullopt if they enter 0.
     */
    std::optional<int> readIntOrCancel(const std::string& prompt)
    {
        while (true)
        {
            std::cout << prompt;

            int value = 0;
            if (std::cin >> value)
            {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                if (value == 0)
                {
                    return std::nullopt;
                }

                return value;
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid number. Try again.\n";
        }
    }

    /**
     * @brief Reads a line of text or returns std::nullopt if the user enters "0".
     *
     * Displays the given prompt, then reads an entire line including spaces.
     *
     * @param prompt The message displayed before reading input.
     * @return The full line entered by the user, or std::nullopt if they enter "0".
     */
    std::optional<std::string> readLineOrCancel(const std::string& prompt)
    {
        std::cout << prompt;
        std::string s;
        std::getline(std::cin, s);

        if (s == "0")
        {
            return std::nullopt;
        }

        return s;
    }

    /**
     * @brief Represents the next navigation choice after completing an action.
     *
     * This enum is used to decide whether the user wants to return to the
     * main menu or repeat the same action again.
     */
    enum class NextAction
    {
        MainMenu,
        Repeat
    };

    /**
     * @brief Returns the user's choice to either repeat the action or return to the main menu.
     *
     * @param actionText The text describing the current action.
     * @return The user's choice.
     */
    NextAction askRepeatOrMainMenu(const std::string& actionText)
    {
        while (true)
        {
            std::cout << "\nEnter 0 to return to the main menu, or 00 to "
                    << actionText << " again: ";

            std::string choice;
            std::getline(std::cin, choice);

            if (choice == "0")
            {
                return NextAction::MainMenu;
            }

            if (choice == "00")
            {
                return NextAction::Repeat;
            }

            std::cout << "Invalid choice. Please enter 0 or 00.\n";
        }
    }


    /**
     * @brief Returns true if the string is all spaces/tabs/newlines (or empty).
     *
     * @param s The string to check.
     * @return True if the string is blank, false otherwise.
     */
    bool isBlank(const std::string& s)
    {
        for (unsigned char ch : s)
        {
            if (!std::isspace(ch))
                return false;
        }
        return true;
    }

    /**
     * @brief Reads a required line of text from standard input.
     *
     * Displays the given prompt, then reads an entire line including spaces.
     *
     * @param prompt The message displayed before reading input.
     * @param fieldName The name of the field being read.
     * @return The full line entered by the user.
     */
    std::optional<std::string> readRequiredLineOrCancel(const std::string& prompt,
                                                    const std::string& fieldName)
    {
        while (true)
        {
            const std::optional<std::string> input = readLineOrCancel(prompt);

            if (!input.has_value())
            {
                return std::nullopt;
            }

            if (input.value().empty() || isBlank(input.value()))
            {
                std::cout << fieldName << " cannot be empty. Try again.\n";
                continue;
            }

            return input;
        }
    }

    /**
     * @brief Prints a standardized "Not implemented yet" message for a feature.
     *
     * @param feature The name of the feature that is not implemented.
     * @param owner The name of the team member responsible for implementing it.
     */
    void printNotImplemented(const std::string& feature, const std::string& owner)
    {
        std::cout << "[Not implemented yet] " << feature << " (Assigned to: " << owner << ")\n";
    }

    /**
     * @brief Converts a TaskStatus enum to a string for display.
     *
     * @param status The task status to convert.
     * @return The string representation of the task status.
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

    /**
     * @brief Converts a TaskPriority enum to a string for display.
     *
     * @param priority The task priority to convert.
     * @return The string representation of the task priority.
     */
    std::string taskPriorityToString(TaskPriority priority)
    {
        switch (priority)
        {
            case TaskPriority::Low: return "Low";
            case TaskPriority::Medium: return "Medium";
            case TaskPriority::High: return "High";
            default: return "Unknown";
        }
    }

    /**
    * @brief Prints the main menu to the console.
    *
    * The menu lists all available actions grouped by category, along with
    * the team member responsible for each action. This function is called
    * at the start of each loop iteration to show the user their options.
    */
    void printMenu()
    {
    std::cout << "\n========================================\n";
    std::cout << "      Task / Project Management CLI\n";
    std::cout << "========================================\n";

    std::cout << "\n--- Project Management ---\n";
    std::cout << " 1) Create Project        (Abbas)\n";
    std::cout << " 2) List Projects         (Abbas)\n";
    std::cout << " 3) Delete Project        (Lloyd)\n";
    std::cout << " 4) View Project Details  (Abbas)\n";
    std::cout << " 5) Update Project        (Abbas)\n";

    std::cout << "\n--- Task Management ---\n";
    std::cout << " 6) Create Task           (Junaid)\n";
    std::cout << " 7) Delete Task           (Junaid)\n";
    std::cout << " 8) List Tasks            (Illia)\n";
    std::cout << " 9) View Task Details     (Lloyd)\n";
    std::cout << "10) Update Task           (Illia)\n";
    std::cout << "11) Change Task Status    (Illia)\n";
    std::cout << "12) Filter Tasks          (Illia)\n";
    std::cout << "13) Sort Tasks            (Illia)\n";

    std::cout << "\n--- User Management ---\n";
    std::cout << "14) Create User           (Junaid)\n";
    std::cout << "15) List Users            (Junaid)\n";
    std::cout << "16) Update User           (Junaid)\n";
    std::cout << "17) Delete User           (Junaid)\n";

    std::cout << "\n--- Assignment ---\n";
    std::cout << "18) Assign Task           (Lloyd)\n";
    std::cout << "19) Unassign Task         (Lloyd)\n";
    std::cout << "20) View Tasks By User    (Lloyd)\n";

    std::cout << "\n--- Logs / Reports ---\n";
    std::cout << "21) View Activity Log     (Abdullah)\n";
    std::cout << "22) View Task Log         (Abdullah)\n";
    std::cout << "23) Generate Summary      (Abdullah)\n";

    std::cout << "\n--- Persistence ---\n";
    std::cout << "24) Save                  (Abdullah)\n";
    std::cout << "25) Load                  (Abdullah)\n";

    std::cout << "\n 0) Exit\n";
    std::cout << "----------------------------------------\n";
    }
} // anonymous namespace

/**
 * @brief Constructs a TaskManagementSystem object.
 *
 * Initializes the managers and services required by the application,
 * including project management, user management, activity logging,
 * and summary report generation.
 */
TaskManagementSystem::TaskManagementSystem()
    : projectManager_(),
      userManager_(),
      activityLog_(),
      reportService_()
{
}

/**
 * @brief Runs the main command-line interface loop.
 *
 * Continuously displays the main menu, reads the user's selection,
 * and dispatches control to the corresponding feature handler until
 * the user chooses to exit the application.
 *
 * This function acts as the main controller for the CLI workflow.
 */
void TaskManagementSystem::run()
{
    while (true)
    {
        clearScreen();
        printMenu();

        const int choice = readInt("Choose an option: ");

        switch (choice)
        {
            // Abbas
        case 1:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Create Project ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                std::optional<std::string> name;
                while (true)
                {
                    name = readLineOrCancel("Project name: ");
                    if (!name.has_value())
                    {
                        break;
                    }

                    if (name->empty())
                    {
                        std::cout << "Project name cannot be empty. Please try again.\n";
                        continue;
                    }

                    break;
                }

                if (!name.has_value())
                {
                    break;
                }

                std::optional<std::string> description;
                while (true)
                {
                    description = readLineOrCancel("Project description: ");
                    if (!description.has_value())
                    {
                        break;
                    }

                    if (description->empty())
                    {
                        std::cout << "Project description cannot be empty. Please try again.\n";
                        continue;
                    }

                    break;
                }

                if (!description.has_value())
                {
                    break;
                }

                createProject(name.value(), description.value());

                const NextAction nextAction = askRepeatOrMainMenu("create a project");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }


        
        case 2:
        {
            clearScreen();
            std::cout << "=== List Projects ===\n\n";

            listProjects();

            pauseScreen();
            break;
        }

        case 3:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Delete Project ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found. Nothing to delete.\n";
                    pauseScreen();
                    break;
                }

                std::cout << "Available Projects:\n";
                std::cout << std::left
                        << std::setw(6) << "ID"
                        << std::setw(22) << "Name"
                        << "Description\n";
                std::cout << "--------------------------------------------------\n";

                for (const Project* project : projects)
                {
                    if (!project) continue;

                    std::cout << std::left
                            << std::setw(6) << project->getId()
                            << std::setw(22) << project->getName()
                            << project->getDescription()
                            << "\n";
                }

                std::cout << "\n";

                int projectId = 0;
                Project* project = nullptr;

                while (true)
                {
                    const std::optional<int> chosenProjectId =
                        readIntOrCancel("Project ID to delete: ");
                    if (!chosenProjectId.has_value())
                    {
                        projectId = 0;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (projectId == 0)
                {
                    break;
                }

                deleteProject(projectId);

                const NextAction nextAction = askRepeatOrMainMenu("delete a project");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 4:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== View Project Details ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found.\n";
                    pauseScreen();
                    break;
                }

                listProjects();
                std::cout << "\n";

                std::optional<int> selectedProjectId;

                while (true)
                {
                    const std::optional<int> projectId = readIntOrCancel("Project ID: ");
                    if (!projectId.has_value())
                    {
                        selectedProjectId = std::nullopt;
                        break;
                    }

                    if (!projectManager_.findProjectById(projectId.value()))
                    {
                        std::cout << "Project with ID " << projectId.value()
                                << " not found. Try again.\n";
                        continue;
                    }

                    selectedProjectId = projectId.value();
                    break;
                }

                if (!selectedProjectId.has_value())
                {
                    break;
                }

                clearScreen();
                viewProjectDetails(selectedProjectId.value());

                const NextAction nextAction = askRepeatOrMainMenu("view project details");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 5:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Update Project ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found.\n";
                    pauseScreen();
                    break;
                }

                listProjects();
                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (!project)
                {
                    break;
                }

                const std::optional<std::string> name =
                    readRequiredLineOrCancel("New project name: ", "Project name");
                if (!name.has_value())
                {
                    break;
                }

                const std::optional<std::string> description =
                    readRequiredLineOrCancel("New project description: ", "Project description");
                if (!description.has_value())
                {
                    break;
                }

                updateProject(projectId, name.value(), description.value());

                const NextAction nextAction = askRepeatOrMainMenu("update a project");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 6:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Create Task ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found. Create a project first.\n";
                    pauseScreen();
                    break;
                }

                std::cout << "Available Projects:\n";
                std::cout << std::left
                        << std::setw(6) << "ID"
                        << std::setw(22) << "Name"
                        << "Description\n";
                std::cout << "--------------------------------------------------\n";

                for (const Project* project : projects)
                {
                    if (!project) continue;
                    std::cout << std::left
                            << std::setw(6) << project->getId()
                            << std::setw(22) << project->getName()
                            << project->getDescription()
                            << "\n";
                }

                std::cout << "\n";


                std::optional<int> selectedProjectId;
                while (true)
                {
                    const std::optional<int> projectId = readIntOrCancel("Project ID: ");
                    if (!projectId.has_value())
                    {
                        break;
                    }

                    if (!projectManager_.findProjectById(projectId.value()))
                    {
                        std::cout << "Project with ID " << projectId.value()
                                << " not found. Try again.\n";
                        continue;
                    }

                    selectedProjectId = projectId.value();
                    break;
                }

                if (!selectedProjectId.has_value())
                {
                    break;
                }


                const std::optional<std::string> title =
                    readRequiredLineOrCancel("Task title: ", "Task title");
                if (!title.has_value())
                {
                    break;
                }

                const std::optional<std::string> description =
                    readRequiredLineOrCancel("Task description: ", "Task description");
                if (!description.has_value())
                {
                    break;
                }

                // Read priority input in a loop until it's valid or the user cancels.
                std::optional<TaskPriority> selectedPriority;
                while (true)
                {
                    const std::optional<int> priorityChoice =
                        readIntOrCancel("Priority (1=Low, 2=Medium, 3=High): ");

                    if (!priorityChoice.has_value())
                    {
                        break;
                    }

                    if (priorityChoice.value() == 1)
                    {
                        selectedPriority = TaskPriority::Low;
                        break;
                    }

                    if (priorityChoice.value() == 2)
                    {
                        selectedPriority = TaskPriority::Medium;
                        break;
                    }

                    if (priorityChoice.value() == 3)
                    {
                        selectedPriority = TaskPriority::High;
                        break;
                    }

                    std::cout << "Invalid priority. Try again.\n";
                }

                if (!selectedPriority.has_value())
                {
                    break;
                }

                

                std::optional<TaskStatus> selectedStatus;
                while (true)
                {
                    const std::optional<int> statusChoice =
                        readIntOrCancel("Status (1=To Do, 2=In Progress, 3=Done): ");

                    if (!statusChoice.has_value())
                    {
                        break;
                    }

                    if (statusChoice.value() == 1)
                    {
                        selectedStatus = TaskStatus::ToDo;
                        break;
                    }

                    if (statusChoice.value() == 2)
                    {
                        selectedStatus = TaskStatus::InProgress;
                        break;
                    }

                    if (statusChoice.value() == 3)
                    {
                        selectedStatus = TaskStatus::Done;
                        break;
                    }

                    std::cout << "Invalid status. Try again.\n";
                }

                if (!selectedStatus.has_value())
                {
                    break;
                }

                // Read due date input in a loop until it's valid or the user cancels.
                std::optional<std::string> dueDateInput;
                while (true)
                {
                    dueDateInput = readRequiredLineOrCancel("Due date (YYYY-MM-DD or NONE): ",
                                                            "Due date");
                    if (!dueDateInput.has_value())
                    {
                        break;
                    }

                    if (dueDateInput.value() == "NONE" || dueDateInput.value() == "none")
                    {
                        break;
                    }

                    std::istringstream iss(dueDateInput.value());
                    int year;
                    int month;
                    int day;
                    char dash1;
                    char dash2;

                    if (!(iss >> year >> dash1 >> month >> dash2 >> day) ||
                        dash1 != '-' || dash2 != '-')
                    {
                        std::cout << "Invalid due date format. Try again.\n";
                        continue;
                    }

                    const std::chrono::year_month_day ymd{
                        std::chrono::year{year},
                        std::chrono::month{static_cast<unsigned>(month)},
                        std::chrono::day{static_cast<unsigned>(day)}
                    };

                    if (!ymd.ok())
                    {
                        std::cout << "Invalid calendar date. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (!dueDateInput.has_value())
                {
                    break;
                }

                std::optional<std::chrono::sys_days> dueDate = std::nullopt;

                if (dueDateInput.value() != "NONE" && dueDateInput.value() != "none")
                {
                    std::istringstream iss(dueDateInput.value());
                    int year;
                    int month;
                    int day;
                    char dash1;
                    char dash2;

                    iss >> year >> dash1 >> month >> dash2 >> day;

                    const std::chrono::year_month_day ymd{
                        std::chrono::year{year},
                        std::chrono::month{static_cast<unsigned>(month)},
                        std::chrono::day{static_cast<unsigned>(day)}
                    };

                    dueDate = std::chrono::sys_days{ymd};
                }

                createTask(selectedProjectId.value(),
                    title.value(),
                    description.value(),
                    selectedPriority.value(),
                    dueDate,
                    selectedStatus.value());    

                const NextAction nextAction = askRepeatOrMainMenu("create a task");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        
        case 7:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Delete Task ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found, so there are no tasks to delete.\n";
                    pauseScreen();
                    break;
                }

                std::cout << "Available Projects:\n";
                std::cout << std::left
                        << std::setw(6) << "ID"
                        << std::setw(22) << "Name"
                        << "Description\n";
                std::cout << "--------------------------------------------------\n";

                for (const Project* project : projects)
                {
                    if (!project) continue;

                    std::cout << std::left
                            << std::setw(6) << project->getId()
                            << std::setw(22) << project->getName()
                            << project->getDescription()
                            << "\n";
                }

                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                clearScreen();

                const std::vector<const Task*> tasks = project->listTasks();

                std::cout << "\nTasks in project \"" << project->getName() << "\":\n";
                std::cout << std::left
                        << std::setw(8) << "ID"
                        << std::setw(25) << "Title"
                        << std::setw(15) << "Status"
                        << "Priority\n";
                std::cout << "--------------------------------------------------------------\n";

                for (const Task* task : tasks)
                {
                    if (!task) continue;

                    std::cout << std::left
                            << std::setw(8) << task->getId()
                            << std::setw(25) << task->getTitle()
                            << std::setw(15) << taskStatusToString(task->getStatus())
                            << taskPriorityToString(task->getPriority())
                            << "\n";
                }

                std::cout << "\n";

                int taskId = 0;

                while (true)
                {
                    const std::optional<int> chosenTaskId = readIntOrCancel("Task ID to delete: ");
                    if (!chosenTaskId.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    taskId = chosenTaskId.value();

                    if (project->findTaskById(taskId) == nullptr)
                    {
                        std::cout << "Task with ID " << taskId
                                  << " not found in project ID " << projectId
                                  << ". Try again.\n";
                        continue;
                    }

                    break;
                }

                if (taskId == 0)
                {
                    break;
                }

                deleteTask(projectId, taskId);

                const NextAction nextAction = askRepeatOrMainMenu("delete a task");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 8:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== List Tasks ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found, so there are no tasks to list.\n";
                    pauseScreen();
                    break;
                }

                std::cout << "Available Projects:\n";
                std::cout << std::left
                        << std::setw(6) << "ID"
                        << std::setw(22) << "Name"
                        << "Description\n";
                std::cout << "--------------------------------------------------\n";

                for (const Project* project : projects)
                {
                    if (!project) continue;

                    std::cout << std::left
                            << std::setw(6) << project->getId()
                            << std::setw(22) << project->getName()
                            << project->getDescription()
                            << "\n";
                }

                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId =
                        readIntOrCancel("Enter project ID: ");
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                clearScreen();
                listTasks(projectId);

                const NextAction nextAction = askRepeatOrMainMenu("list tasks");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        // Even better UX:
        // show the tasks first before asking for Task ID
        case 9:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== View Task Details ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found, so there are no tasks to view.\n";
                    pauseScreen();
                    break;
                }

                std::cout << "Available Projects:\n";
                std::cout << std::left
                        << std::setw(6) << "ID"
                        << std::setw(22) << "Name"
                        << "Description\n";
                std::cout << "--------------------------------------------------\n";

                for (const Project* project : projects)
                {
                    if (!project) continue;

                    std::cout << std::left
                            << std::setw(6) << project->getId()
                            << std::setw(22) << project->getName()
                            << project->getDescription()
                            << "\n";
                }

                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                
                std::cout << "\nTasks in project \"" << project->getName() << "\":\n";
                std::cout << std::left
                        << std::setw(6) << "ID"
                        << std::setw(24) << "Title"
                        << "\n";
                std::cout << "------------------------------\n";

                for (const Task* task : project->listTasks())
                {
                    if (!task) continue;

                    std::cout << std::left
                            << std::setw(6) << task->getId()
                            << std::setw(24) << task->getTitle()
                            << "\n";
                }

                std::cout << "\n";

                int taskId = 0;

                while (true)
                {
                    const std::optional<int> chosenTaskId = readIntOrCancel("Task ID: ");
                    if (!chosenTaskId.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    taskId = chosenTaskId.value();

                    if (project->findTaskById(taskId) == nullptr)
                    {
                        std::cout << "Task with ID " << taskId
                                  << " not found in project ID " << projectId
                                  << ". Try again.\n";
                        continue;
                    }

                    break;
                }

                if (taskId == 0)
                {
                    break;
                }

                clearScreen();
                viewTaskDetails(projectId, taskId);

                const NextAction nextAction = askRepeatOrMainMenu("view task details");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }

                continue;
            }

            break;
        }

        case 10:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Update Task ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found.\n";
                    pauseScreen();
                    break;
                }

                listProjects();
                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");

                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                clearScreen();

                listTasks(projectId);
                std::cout << "\n";

                int taskId = 0;

                while (true)
                {
                    const std::optional<int> chosenTaskId = readIntOrCancel("Task ID: ");
                    if (!chosenTaskId.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    taskId = chosenTaskId.value();

                    if (project->findTaskById(taskId) == nullptr)
                    {
                        std::cout << "Task with ID " << taskId
                                  << " not found in project ID " << projectId
                                  << ". Try again.\n";
                        continue;
                    }

                    break;
                }

                if (taskId == 0)
                {
                    break;
                }

                updateTask(projectId, taskId);

                const NextAction nextAction = askRepeatOrMainMenu("update a task");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }
        
        case 11:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Change Task Status ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found.\n";
                    pauseScreen();
                    break;
                }

                listProjects();
                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");
                    
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                clearScreen();
                listTasks(projectId);
                std::cout << "\n";

                int taskId = 0;

                while (true)
                {
                    const std::optional<int> chosenTaskId = readIntOrCancel("Task ID: ");
                    if (!chosenTaskId.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    taskId = chosenTaskId.value();

                    if (project->findTaskById(taskId) == nullptr)
                    {
                        std::cout << "Task with ID " << taskId
                                  << " not found in project ID " << projectId
                                  << ". Try again.\n";
                        continue;
                    }

                    break;
                }

                if (taskId == 0)
                {
                    break;
                }

                TaskStatus newStatus = TaskStatus::ToDo;

                while (true)
                {
                    std::cout << "New Status:\n";
                    std::cout << "1) To Do\n";
                    std::cout << "2) In Progress\n";
                    std::cout << "3) Done\n";

                    const std::optional<int> statusChoice = readIntOrCancel("Choose status: ");
                    if (!statusChoice.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    if (statusChoice.value() == 1)
                    {
                        newStatus = TaskStatus::ToDo;
                        break;
                    }
                    else if (statusChoice.value() == 2)
                    {
                        newStatus = TaskStatus::InProgress;
                        break;
                    }
                    else if (statusChoice.value() == 3)
                    {
                        newStatus = TaskStatus::Done;
                        break;
                    }
                    else
                    {
                        std::cout << "Invalid status choice. Try again.\n";
                    }
                }

                if (taskId == 0)
                {
                    break;
                }

                changeTaskStatus(projectId, taskId, newStatus);

                const NextAction nextAction = askRepeatOrMainMenu("change task status");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 12:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Filter Tasks ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                filterTasks();

                const NextAction nextAction = askRepeatOrMainMenu("filter tasks");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 13:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Sort Tasks ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                sortTasks();

                const NextAction nextAction = askRepeatOrMainMenu("sort tasks");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 14:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Create User ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const std::optional<std::string> name =
                    readRequiredLineOrCancel("User name: ", "User name");
                if (!name.has_value())
                {
                    break;
                }

                // Read email input in a loop until it's valid or the user cancels.
                std::optional<std::string> email;
                while (true)
                {
                    email = readRequiredLineOrCancel("User email: ", "User email");
                    if (!email.has_value())
                    {
                        break;
                    }

                    if (email.value().find('@') == std::string::npos)
                    {
                        std::cout << "Invalid email input. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (!email.has_value())
                {
                    break;
                }

                createUser(name.value(), email.value());

                const NextAction nextAction = askRepeatOrMainMenu("create a user");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 15:
        {
            clearScreen();
            std::cout << "=== List Users ===\n\n";

            listUsers();

            pauseScreen();
            break;
        }

        case 16:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Update User ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto users = userManager_.getAllUsers();

                if (users.empty())
                {
                    std::cout << "No users found.\n";
                    pauseScreen();
                    break;
                }

                listUsers();
                std::cout << "\n";

                int userId = 0;
                const User* user = nullptr;

                while (true)
                {
                    const std::optional<int> chosenUserId = readIntOrCancel("User ID: ");
                    if (!chosenUserId.has_value())
                    {
                        userId = 0;
                        break;
                    }

                    userId = chosenUserId.value();
                    user = userManager_.findUserById(userId);

                    if (!user)
                    {
                        std::cout << "User with ID " << userId << " not found. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (userId == 0)
                {
                    break;
                }

                std::cout << "\n";
                const std::optional<std::string> name =
                    readLineOrCancel("New user name: ");
                if (!name.has_value())
                {
                    break;
                }

                std::optional<std::string> email;

                while (true)
                {
                    email = readLineOrCancel("New user email: ");
                    if (!email.has_value())
                    {
                        break;
                    }

                    if (email.value().find('@') == std::string::npos)
                    {
                        std::cout << "Invalid email input. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (!email.has_value())
                {
                    break;
                }

                updateUser(userId, name.value(), email.value());

                const NextAction nextAction = askRepeatOrMainMenu("update a user");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 17:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Delete User ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto users = userManager_.getAllUsers();

                if (users.empty())
                {
                    std::cout << "No users found.\n";
                    pauseScreen();
                    break;
                }

                listUsers();
                std::cout << "\n";

                int userId = 0;

                while (true)
                {
                    const std::optional<int> chosenUserId = readIntOrCancel("User ID to delete: ");
                    if (!chosenUserId.has_value())
                    {
                        userId = 0;
                        break;
                    }

                    userId = chosenUserId.value();

                    if (userManager_.findUserById(userId) == nullptr)
                    {
                        std::cout << "User with ID " << userId << " not found. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (userId == 0)
                {
                    break;
                }

                deleteUser(userId);

                const NextAction nextAction = askRepeatOrMainMenu("delete a user");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 18:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Assign Task ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto users = userManager_.getAllUsers();
                const auto projects = projectManager_.getAllProjects();

                if (users.empty())
                {
                    std::cout << "No users found. Create a user first.\n";
                    pauseScreen();
                    break;
                }

                if (projects.empty())
                {
                    std::cout << "No projects found.\n";
                    pauseScreen();
                    break;
                }

                listProjects();
                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                clearScreen();

                listTasks(projectId);
                std::cout << "\n";
                listUsers();
                std::cout << "\n";

                int taskId = 0;

                while (true)
                {
                    const std::optional<int> chosenTaskId = readIntOrCancel("Task ID: ");
                    if (!chosenTaskId.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    taskId = chosenTaskId.value();

                    if (project->findTaskById(taskId) == nullptr)
                    {
                        std::cout << "Task with ID " << taskId
                                  << " not found in project ID " << projectId
                                  << ". Try again.\n";
                        continue;
                    }

                    break;
                }

                if (taskId == 0)
                {
                    break;
                }

                int userId = 0;

                while (true)
                {
                    const std::optional<int> chosenUserId = readIntOrCancel("User ID: ");
                    if (!chosenUserId.has_value())
                    {
                        userId = 0;
                        break;
                    }

                    userId = chosenUserId.value();

                    if (userManager_.findUserById(userId) == nullptr)
                    {
                        std::cout << "User with ID " << userId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (userId == 0)
                {
                    break;
                }

                assignTask(projectId, taskId, userId);

                const NextAction nextAction = askRepeatOrMainMenu("assign a task");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 19:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== Unassign Task ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found.\n";
                    pauseScreen();
                    break;
                }

                listProjects();
                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                clearScreen();
                listTasks(projectId);
                std::cout << "\n";

                int taskId = 0;

                while (true)
                {
                    const std::optional<int> chosenTaskId = readIntOrCancel("Task ID: ");
                    if (!chosenTaskId.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    taskId = chosenTaskId.value();

                    if (project->findTaskById(taskId) == nullptr)
                    {
                        std::cout << "Task with ID " << taskId
                                  << " not found in project ID " << projectId
                                  << ". Try again.\n";
                        continue;
                    }

                    break;
                }

                if (taskId == 0)
                {
                    break;
                }

                unassignTask(projectId, taskId);

                const NextAction nextAction = askRepeatOrMainMenu("unassign a task");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 20:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== View Tasks By User ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto users = userManager_.getAllUsers();

                if (users.empty())
                {
                    std::cout << "No users found.\n";
                    pauseScreen();
                    break;
                }

                listUsers();
                std::cout << "\n";

                int userId = 0;
                const User* user = nullptr;

                while (true)
                {
                    const std::optional<int> chosenUserId = readIntOrCancel("User ID: ");
                    if (!chosenUserId.has_value())
                    {
                        userId = 0;
                        break;
                    }

                    userId = chosenUserId.value();
                    user = userManager_.findUserById(userId);

                    if (!user)
                    {
                        std::cout << "User with ID " << userId << " not found. Try again.\n";
                        continue;
                    }

                    break;
                }

                if (userId == 0)
                {
                    break;
                }

                clearScreen();
                viewTasksByUser(userId);

                const NextAction nextAction = askRepeatOrMainMenu("view tasks by user");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 21:
        {
            clearScreen();
            std::cout << "=== View Activity Log ===\n\n";

            viewActivityLogAll();

            pauseScreen();
            break;
        }

        case 22:
        {
            while (true)
            {
                clearScreen();
                std::cout << "=== View Task Log ===\n\n";
                std::cout << "Enter 0 at any prompt to return to the main menu.\n\n";

                const auto projects = projectManager_.getAllProjects();

                if (projects.empty())
                {
                    std::cout << "No projects found, so there are no task logs to view.\n";
                    pauseScreen();
                    break;
                }

                std::cout << "Available Projects:\n";
                std::cout << std::left
                        << std::setw(6) << "ID"
                        << std::setw(22) << "Name"
                        << "Description\n";
                std::cout << "--------------------------------------------------\n";

                for (const Project* project : projects)
                {
                    if (!project) continue;

                    std::cout << std::left
                            << std::setw(6) << project->getId()
                            << std::setw(22) << project->getName()
                            << project->getDescription()
                            << "\n";
                }

                std::cout << "\n";

                Project* project = nullptr;
                int projectId = 0;

                while (true)
                {
                    const std::optional<int> chosenProjectId = readIntOrCancel("Project ID: ");
                    if (!chosenProjectId.has_value())
                    {
                        project = nullptr;
                        break;
                    }

                    projectId = chosenProjectId.value();
                    project = projectManager_.findProjectById(projectId);

                    if (!project)
                    {
                        std::cout << "Project with ID " << projectId
                                  << " not found. Try again.\n";
                        continue;
                    }

                    if (project->listTasks().empty())
                    {
                        std::cout << "There are no tasks in project \""
                                  << project->getName()
                                  << "\". Try again.\n";
                        project = nullptr;
                        continue;
                    }

                    break;
                }

                if (project == nullptr)
                {
                    break;
                }

                std::cout << "\n";
                std::cout << "Tasks in project \"" << project->getName() << "\":\n";
                std::cout << std::left
                        << std::setw(6)  << "ID"
                        << std::setw(25) << "Title"
                        << std::setw(12) << "Status"
                        << std::setw(10) << "Priority"
                        << "Assignee\n";
                std::cout << "--------------------------------------------------------------------------------\n";

                for (const Task* task : project->listTasks())
                {
                    if (!task) continue;

                    std::string assigneeText = "None";
                    const std::optional<int> assigneeId = task->getAssigneeUserId();

                    if (assigneeId.has_value())
                    {
                        const User* assignee = userManager_.findUserById(assigneeId.value());
                        if (assignee)
                        {
                            assigneeText = assignee->getName();
                        }
                        else
                        {
                            assigneeText = "User ID " + std::to_string(assigneeId.value());
                        }
                    }

                    std::cout << std::left
                            << std::setw(6)  << task->getId()
                            << std::setw(25) << task->getTitle()
                            << std::setw(12) << taskStatusToString(task->getStatus())
                            << std::setw(10) << taskPriorityToString(task->getPriority())
                            << assigneeText
                            << "\n";
                }

                std::cout << "\n";

                int taskId = 0;

                while (true)
                {
                    const std::optional<int> chosenTaskId = readIntOrCancel("Task ID: ");
                    if (!chosenTaskId.has_value())
                    {
                        taskId = 0;
                        break;
                    }

                    taskId = chosenTaskId.value();

                    if (project->findTaskById(taskId) == nullptr)
                    {
                        std::cout << "Task with ID " << taskId
                                  << " not found in project ID " << projectId
                                  << ". Try again.\n";
                        continue;
                    }

                    break;
                }

                if (taskId == 0)
                {
                    break;
                }

                clearScreen();
                std::cout << "=== View Task Log ===\n\n";
                viewActivityLogForTask(taskId);

                const NextAction nextAction = askRepeatOrMainMenu("view a task log");
                if (nextAction == NextAction::MainMenu)
                {
                    break;
                }
            }

            break;
        }

        case 23:
        {
            clearScreen();
            std::cout << "=== Generate Summary Report ===\n\n";

            generateSummaryReport();

            pauseScreen();
            break;
        }

        case 24:
        {
            clearScreen();
            std::cout << "=== Save ===\n\n";

            save("task_manager_state.txt");

            pauseScreen();
            break;
        }

        case 25:
        {
            clearScreen();
            std::cout << "=== Load ===\n\n";

            load("task_manager_state.txt");

            pauseScreen();
            break;
        }


        case 0:
            clearScreen();
            std::cout << "Goodbye.\n";
            return;

        default:
            clearScreen();
            std::cout << "Unknown option. Try again.\n";
            pauseScreen();
            break;
        }
    }
}

/**
 * @brief Loads the complete system state from a file.
 *
 * Reconstructs users, projects, and tasks from a tagged text file format.
 * Temporary manager objects are used during parsing so that the current
 * application state is preserved if loading fails due to malformed input.
 *
 * The file is expected to contain the following sections in order:
 * - USERS <count>
 * - PROJECTS <count>
 * - TASKS <count>
 *
 * Task records include project association, status, priority, optional
 * due date, and optional assigned user ID.
 *
 * @param path The path to the input file containing the saved system state.
 */


void TaskManagementSystem::load(const std::string& path)
{
    
    std::ifstream in(path);
    if (!in) {
        std::cout << "Error: file '" << path << "' not found.\n";
        return;
    }

    ProjectManager tempProjectManager;
    UserManager tempUserManager;

    std::string tag;
    int count = 0;

    // Load all user records from the file.
    if (!(in >> tag >> count) || tag != "USERS") {
        std::cout << "Error: bad file format (USERS).\n";
        return;
    }
    in.ignore(1000, '\n');

    for (int i = 0; i < count; i++) {
        std::string line;
        std::getline(in, line);
        std::istringstream ss(line);
        std::string idStr, name, email;
        std::getline(ss, idStr, '|');
        std::getline(ss, name, '|');
        std::getline(ss, email, '|');

        tempUserManager.createUserWithId(std::stoi(idStr), name, email);
    }

    // Load all project records from the file.
    if (!(in >> tag >> count) || tag != "PROJECTS") {
        std::cout << "Error: bad file format (PROJECTS).\n";
        return;
    }
    in.ignore(1000, '\n');

    for (int i = 0; i < count; i++) {
        std::string line;
        std::getline(in, line);
        std::istringstream ss(line);
        std::string idStr, name, description;
        std::getline(ss, idStr, '|');
        std::getline(ss, name, '|');
        std::getline(ss, description, '|');
        tempProjectManager.createProjectWithId(std::stoi(idStr), name, description);
    }

    // Load all task records and attach them to their corresponding projects.
    if (!(in >> tag >> count) || tag != "TASKS") {
        std::cout << "Error: bad file format (TASKS).\n";
        return;
    }
    in.ignore(1000, '\n');

    // For tasks, we need to read the project ID first to know which project to add the task to.
    for (int i = 0; i < count; i++) {
        std::string line;
        std::getline(in, line);
        std::istringstream ss(line);

        std::string taskIdStr, projectIdStr, title, description;
        std::string statusStr, priorityStr, dueStr, assigneeStr;
        std::getline(ss, taskIdStr, '|');
        std::getline(ss, projectIdStr, '|');
        std::getline(ss, title, '|');
        std::getline(ss, description, '|');
        std::getline(ss, statusStr, '|');
        std::getline(ss, priorityStr, '|');
        std::getline(ss, dueStr, '|');
        std::getline(ss, assigneeStr, '|');

        TaskStatus status = TaskStatus::ToDo;
        if (statusStr == "InProgress") status = TaskStatus::InProgress;
        else if (statusStr == "Done")  status = TaskStatus::Done;

        TaskPriority priority = TaskPriority::Medium;
        if (priorityStr == "Low")  priority = TaskPriority::Low;
        else if (priorityStr == "High") priority = TaskPriority::High;

        Task::DueDate dueDate;
        if (dueStr != "NONE") {
            int y, m, d;
            char dash;
            std::istringstream dss(dueStr);
            dss >> y >> dash >> m >> dash >> d;
            std::chrono::year_month_day ymd{
                std::chrono::year{y},
                std::chrono::month{static_cast<unsigned>(m)},
                std::chrono::day{static_cast<unsigned>(d)}
            };
            dueDate = std::chrono::sys_days{ymd};
        }

        int projectId = std::stoi(projectIdStr);
        Project* p = tempProjectManager.findProjectById(projectId);
        if (!p) {
            std::cout << "Warning: project " << projectId << " not found, skipping task.\n";
            continue;
        }

        int taskId = std::stoi(taskIdStr);
        Task& t = p->createTaskWithId(taskId, title, description, status, priority, dueDate);

        if (assigneeStr != "NONE") {
            int userId = std::stoi(assigneeStr);
            if (tempUserManager.findUserById(userId)) {
                t.assignToUser(userId);
            } else {
                std::cout << "Warning: user " << userId << " not found, skipping assignment.\n";
            }
        }
    }

    projectManager_ = std::move(tempProjectManager);
    userManager_ = std::move(tempUserManager);
    std::cout << "System state loaded from '" << path << "'.\n";
}

/**
 * @brief Saves the complete system state to a file.
 *
 * Writes all users, projects, and tasks to the specified file using
 * a simple tagged text format. Task records include project ID,
 * status, priority, optional due date, and optional assignee ID.
 *
 * @param path The path to the output file where the system state will be saved.
 * @return None.
 */

void TaskManagementSystem::save(const std::string& path) const
{
    std::ofstream out(path);
    if (!out) {
        std::cout << "Error: could not open '" << path << "' for writing.\n";
        return;
    }

    const auto users = userManager_.getAllUsers();
    out << "USERS " << users.size() << "\n";
    for (const User* u : users) {
        if (!u) continue;
        out << u->getId() << "|"
            << u->getName() << "|"
            << u->getEmail() << "\n";
    }

    const auto projects = projectManager_.getAllProjects();
    out << "PROJECTS " << projects.size() << "\n";
    for (const Project* p : projects) {
        if (!p) continue;
        out << p->getId() << "|"
            << p->getName() << "|"
            << p->getDescription() << "\n";
    }

    std::vector<std::pair<int, const Task*>> allTasks;
    for (const Project* p : projects) {
        if (!p) continue;
        for (const Task* t : p->listTasks()) {
            if (t) {
                allTasks.push_back({p->getId(), t});
            }
        }
    }

    out << "TASKS " << allTasks.size() << "\n";
    for (const auto& entry : allTasks) {
        const int projectId = entry.first;
        const Task* t = entry.second;
        if (!t) continue;

        std::string dueStr = "NONE";
        if (t->getDueDate().has_value()) {
            std::chrono::year_month_day ymd{t->getDueDate().value()};
            std::ostringstream oss;
            oss << static_cast<int>(ymd.year()) << "-"
                << std::setw(2) << std::setfill('0') << static_cast<unsigned>(ymd.month()) << "-"
                << std::setw(2) << std::setfill('0') << static_cast<unsigned>(ymd.day());
            dueStr = oss.str();
        }

        std::string assigneeStr = "NONE";
        if (t->getAssigneeUserId().has_value()) {
            assigneeStr = std::to_string(t->getAssigneeUserId().value());
        }

        out << t->getId() << "|"
            << projectId << "|"
            << t->getTitle() << "|"
            << t->getDescription() << "|"
            << taskStatusToString(t->getStatus()) << "|"
            << taskPriorityToString(t->getPriority()) << "|"
            << dueStr << "|"
            << assigneeStr << "\n";
    }

    if (!out) {
        std::cout << "Error: failed while writing to '" << path << "'.\n";
        return;
    }

    std::cout << "System state saved to '" << path << "'.\n";
}

/**
 * @brief Creates a new project.
 *
 * Validates the provided project name and, if valid, creates a new project
 * through the ProjectManager.
 *
 * @param name The name of the new project.
 * @param description The description of the new project.
 * @return None.
 */
void TaskManagementSystem::createProject(std::string name, std::string description)
{
    if (isBlank(name))
    {
        std::cout << "Project name cannot be empty. Project not created.\n";
        return;
    }

    Project& created = projectManager_.createProject(std::move(name), std::move(description));
    std::cout << "Project created successfully. ID = " << created.getId() << "\n";
}

/**
 * @brief Lists all projects in the system.
 *
 * Displays every project in a formatted table including project ID,
 * project name, and description.
 *
 * @return None.
 */

void TaskManagementSystem::listProjects() const
{
    const auto projects = projectManager_.getAllProjects();
    if (projects.empty())
    {
        std::cout << "No projects found.\n";
        return;
    }

    std::cout << "Projects:\n";
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(22) << "Name"
              << "Description\n";
    std::cout << "--------------------------------------------------\n";

    for (const Project* p : projects)
    {
        if (!p) continue;
        std::cout << std::left
                  << std::setw(6) << p->getId()
                  << std::setw(22) << p->getName()
                  << p->getDescription()
                  << "\n";
    }
}


// Abbas 

/**
 * @brief Displays detailed information about a project.
 *
 * Shows the project's ID, name, description, and a summary of the tasks
 * currently contained in that project.
 *
 * @param projectId The ID of the project to display.
 * @return None.
 */
void TaskManagementSystem::viewProjectDetails(int projectId) const
{
    const Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found.\n";
        return;
    }

    const auto tasks = project->listTasks();

    std::cout << "\nProject Details\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Project ID: " << project->getId() << "\n";
    std::cout << "Name: " << project->getName() << "\n";
    std::cout << "Description: " << project->getDescription() << "\n";
    std::cout << "Number of Tasks: " << tasks.size() << "\n";

    if (!tasks.empty())
    {
        std::cout << "\nTasks in this project:\n";
        std::cout << std::left
                  << std::setw(6) << "ID"
                  << std::setw(25) << "Title"
                  << std::setw(12) << "Status"
                  << std::setw(10) << "Priority"
                  << "\n";
        std::cout << "---------------------------------------------------------------\n";

        for (const Task* task : tasks)
        {
            if (!task) continue;

            std::cout << std::left
                      << std::setw(6) << task->getId()
                      << std::setw(25) << task->getTitle()
                      << std::setw(12) << taskStatusToString(task->getStatus())
                      << std::setw(10) << taskPriorityToString(task->getPriority())
                      << "\n";
        }
    }
}

// Abbas 
/**
 * @brief Updates an existing project.
 *
 * Validates the project ID and new project name, then updates the
 * stored project name and description if the project exists.
 *
 * @param projectId The ID of the project to update.
 * @param name The new project name.
 * @param description The new project description.
 * @return None.
 */
void TaskManagementSystem::updateProject(int projectId, std::string name, std::string description)
{
    Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found. Project not updated.\n";
        return;
    }

    if (isBlank(name))
    {
        std::cout << "Project name cannot be empty. Project not updated.\n";
        return;
    }

    const bool updated = projectManager_.updateProject(projectId, std::move(name), std::move(description));

    if (!updated)
    {
        std::cout << "Project with ID " << projectId << " not found. Project not updated.\n";
        return;
    }

    std::cout << "Project with ID " << projectId << " updated successfully.\n";
}

/**
 * @brief Deletes a project from the system.
 *
 * Deletes the specified project only if it exists and does not contain
 * any tasks.
 *
 * @param projectId The ID of the project to delete.
 * @return None.
 */
void TaskManagementSystem::deleteProject(int projectId)
{
    Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId
                  << " not found. Project not deleted.\n";
        return;
    }

    if (project->hasTasks())
    {
        std::cout << "Cannot delete project with ID " << projectId
                  << " because it still contains tasks.\n";
        return;
    }

    projectManager_.deleteProject(projectId);

    std::cout << "Project with ID " << projectId
              << " deleted successfully.\n";
}


/**
 * @brief Creates a new task within a project.
 *
 * Validates the input data, finds the target project, creates the task,
 * records the creation in the activity log, and prints the result.
 *
 * @param projectId The ID of the project that will contain the task.
 * @param title The title of the new task.
 * @param description The description of the new task.
 * @param priority The priority assigned to the new task.
 * @param dueDate The optional due date of the task.
 * @param status The initial status of the task.
 * @return None.
 */
void TaskManagementSystem::createTask(int projectId,
                                      std::string title,
                                      std::string description,
                                      TaskPriority priority,
                                      std::optional<std::chrono::sys_days> dueDate,
                                      TaskStatus status)
{
    if (title.empty() || description.empty())
    {
        std::cout << "Missing parameters. Task not created.\n";
        return;
    }

    Project* p = projectManager_.findProjectById(projectId);
    if (p == nullptr)
    {
        std::cout << "Project with ID " << projectId << " not found. Task not created.\n";
        return;
    }

    Task& created = p->createTask(std::move(title), std::move(description),
                                  status, priority, dueDate);

    Task* t = p->findTaskById(created.getId());
    if (t == nullptr)
    {
        std::cout << "Error: Task was not created successfully. Please try again.\n";
        return;
    }

    activityLog_.recordTaskCreated(projectId, created.getId(),
        "Task created with title: " + created.getTitle());

    std::cout << "Task created successfully. ID = " << created.getId()
              << " from project ID = " << projectId << "\n";
}

/**
 * @brief Lists all tasks in a given project.
 *
 * Displays the tasks of the specified project in a formatted table,
 * including ID, title, status, priority, and assignee information.
 *
 * @param projectId The ID of the project whose tasks will be listed.
 * @return None.
 */
void TaskManagementSystem::listTasks(int projectId) const
{
    const Project* project = projectManager_.findProjectById(projectId);
    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found.\n";
        return;
    }

    const auto tasks = project->listTasks();
    if (tasks.empty())
    {
        std::cout << "No tasks found in project \"" << project->getName() << "\".\n";
        return;
    }

    std::cout << "Tasks in project \"" << project->getName() << "\":\n";
    std::cout << std::left
              << std::setw(6)  << "ID"
              << std::setw(25) << "Title"
              << std::setw(12) << "Status"
              << std::setw(10) << "Priority"
              << "Assignee\n";
    std::cout << "--------------------------------------------------------------------------------\n";

    for (const Task* task : tasks)
    {
        if (!task) continue;

        std::string assigneeText = "None";

        const std::optional<int> assigneeId = task->getAssigneeUserId();
        if (assigneeId.has_value())
        {
            const User* assignee = userManager_.findUserById(assigneeId.value());

            if (assignee)
            {
                assigneeText = assignee->getName();
            }
            else
            {
                assigneeText = "User ID " + std::to_string(assigneeId.value());
            }
        }

        std::cout << std::left
                  << std::setw(6)  << task->getId()
                  << std::setw(25) << task->getTitle()
                  << std::setw(12) << taskStatusToString(task->getStatus())
                  << std::setw(10) << taskPriorityToString(task->getPriority())
                  << assigneeText
                  << "\n";
    }
}

/**
 * @brief Displays detailed information about a specific task.
 *
 * Shows the task's project ID, task ID, title, description, status,
 * priority, due date, and assigned user ID.
 *
 * @param projectId The ID of the project containing the task.
 * @param taskId The ID of the task to display.
 * @return None.
 */
void TaskManagementSystem::viewTaskDetails(int projectId, int taskId) const
{
    const Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found.\n";
        return;
    }

    const Task* task = project->findTaskById(taskId);

    if (!task)
    {
        std::cout << "Task with ID " << taskId << " not found in project ID "
                  << projectId << ".\n";
        return;
    }

    auto statusToString = [](TaskStatus status) -> std::string
    {
        switch (status)
        {
        case TaskStatus::ToDo:
            return "To Do";
        case TaskStatus::InProgress:
            return "In Progress";
        case TaskStatus::Done:
            return "Done";
        default:
            return "Unknown";
        }
    };

    auto priorityToString = [](TaskPriority priority) -> std::string
    {
        switch (priority)
        {
        case TaskPriority::Low:
            return "Low";
        case TaskPriority::Medium:
            return "Medium";
        case TaskPriority::High:
            return "High";
        default:
            return "Unknown";
        }
    };

    std::cout << "\nTask Details\n";
    std::cout << "------------------------------\n";
    std::cout << "Project ID: " << projectId << "\n";
    std::cout << "Task ID: " << task->getId() << "\n";
    std::cout << "Title: " << task->getTitle() << "\n";
    std::cout << "Description: " << task->getDescription() << "\n";
    std::cout << "Status: " << statusToString(task->getStatus()) << "\n";
    std::cout << "Priority: " << priorityToString(task->getPriority()) << "\n";

    const auto dueDate = task->getDueDate();
    if (dueDate.has_value())
    {
        std::chrono::year_month_day ymd{dueDate.value()};
        std::cout << "Due Date: "
                << static_cast<int>(ymd.year()) << "-"
                << std::right
                << std::setw(2) << std::setfill('0') << static_cast<unsigned>(ymd.month()) << "-"
                << std::setw(2) << std::setfill('0') << static_cast<unsigned>(ymd.day())
                << std::setfill(' ') << std::left << "\n";
    }
    else
    {
        std::cout << "Due Date: None\n";
    }

    const auto assignee = task->getAssigneeUserId();
    if (assignee.has_value())
    {
        std::cout << "Assigned User ID: " << assignee.value() << "\n";
    }
    else
    {
        std::cout << "Assigned User ID: None\n";
    }
}

// Junaid  

/**
 * @brief Updates an existing task interactively.
 *
 * Prompts the user for optional new task values and updates only the fields
 * that are changed. Records the modification in the activity log.
 *
 * @param projectId The ID of the project containing the task.
 * @param taskId The ID of the task to update.
 * @return None.
 */
void TaskManagementSystem::updateTask(int projectId, int taskId)
{
    Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found.\n";
        return;
    }

    Task* task = project->findTaskById(taskId);

    if (!task)
    {
        std::cout << "Task with ID " << taskId
                  << " not found in project ID " << projectId << ".\n";
        return;
    }

    std::cout << "Enter 0 at any prompt to return to the main menu.\n";
    std::cout << "Leave a field blank to keep its current value.\n\n";

    const std::optional<std::string> newTitle =
        readLineOrCancel("New title [" + task->getTitle() + "]: ");
    if (!newTitle.has_value())
    {
        return;
    }

    if (!newTitle.value().empty())
    {
        if (isBlank(newTitle.value()))
        {
            std::cout << "Task title cannot be only whitespace. Task not updated.\n";
            return;
        }
        task->setTitle(newTitle.value());
    }

    const std::optional<std::string> newDescription =
        readLineOrCancel("New description [" + task->getDescription() + "]: ");
    if (!newDescription.has_value())
    {
        return;
    }

    if (!newDescription.value().empty())
    {
        if (isBlank(newDescription.value()))
        {
            std::cout << "Task description cannot be only whitespace. Task not updated.\n";
            return;
        }
        task->setDescription(newDescription.value());
    }

    std::cout << "Current priority: " << taskPriorityToString(task->getPriority()) << "\n";
    std::cout << "Use blank to keep current priority.\n";

    const std::optional<std::string> priorityInput =
        readLineOrCancel("New priority (1=Low, 2=Medium, 3=High): ");
    if (!priorityInput.has_value())
    {
        return;
    }

    if (!priorityInput.value().empty())
    {
        if (priorityInput.value() == "1")
        {
            task->setPriority(TaskPriority::Low);
        }
        else if (priorityInput.value() == "2")
        {
            task->setPriority(TaskPriority::Medium);
        }
        else if (priorityInput.value() == "3")
        {
            task->setPriority(TaskPriority::High);
        }
        else
        {
            std::cout << "Invalid priority value. Task not updated.\n";
            return;
        }
    }

    std::string duePrompt = "New due date (YYYY-MM-DD, NONE to clear, blank to keep";
    if (task->getDueDate().has_value())
    {
        std::chrono::year_month_day currentYmd{task->getDueDate().value()};
        duePrompt += " [" +
                     std::to_string(static_cast<int>(currentYmd.year())) + "-" +
                     (static_cast<unsigned>(currentYmd.month()) < 10 ? "0" : "") +
                     std::to_string(static_cast<unsigned>(currentYmd.month())) + "-" +
                     (static_cast<unsigned>(currentYmd.day()) < 10 ? "0" : "") +
                     std::to_string(static_cast<unsigned>(currentYmd.day())) + "]";
    }
    else
    {
        duePrompt += " [None]";
    }
    duePrompt += "): ";

    const std::optional<std::string> dueDateInput = readLineOrCancel(duePrompt);
    if (!dueDateInput.has_value())
    {
        return;
    }

    if (!dueDateInput.value().empty())
    {
        if (dueDateInput.value() == "NONE" || dueDateInput.value() == "none")
        {
            task->setDueDate(std::nullopt);
        }
        else
        {
            std::istringstream iss(dueDateInput.value());
            int year = 0;
            int month = 0;
            int day = 0;
            char dash1 = '\0';
            char dash2 = '\0';

            if (!(iss >> year >> dash1 >> month >> dash2 >> day) ||
                dash1 != '-' || dash2 != '-')
            {
                std::cout << "Invalid due date format. Task not updated.\n";
                return;
            }

            const std::chrono::year_month_day ymd{
                std::chrono::year{year},
                std::chrono::month{static_cast<unsigned>(month)},
                std::chrono::day{static_cast<unsigned>(day)}
            };

            if (!ymd.ok())
            {
                std::cout << "Invalid calendar date. Task not updated.\n";
                return;
            }

            task->setDueDate(std::chrono::sys_days{ymd});
        }
    }

    activityLog_.recordTaskEdited(taskId, "Task updated: " + task->getTitle());

    std::cout << "Task with ID " << taskId
              << " updated successfully in project ID " << projectId << ".\n";
}

/**
 * @brief Deletes a task from a project.
 *
 * Removes the specified task from the given project and records
 * the deletion in the activity log if successful.
 *
 * @param projectId The ID of the project containing the task.
 * @param taskId The ID of the task to delete.
 * @return None.
 */
void TaskManagementSystem::deleteTask(int projectId, int taskId)
{
    Project* p = projectManager_.findProjectById(projectId);
    if (p == nullptr)
    {
        std::cout << "Project with ID " << projectId << " not found. Task not deleted.\n";
        return;
    }

    bool deleted = p->deleteTask(taskId);

    if (deleted)
    {
        activityLog_.recordTaskDeleted(projectId, taskId,
            "Task deleted with ID: " + std::to_string(taskId));
        std::cout << "Task with ID " << taskId
                  << " deleted successfully from project ID " << projectId << ".\n";
    }
    else
    {
        std::cout << "Task with ID " << taskId
                  << " not found in project ID " << projectId << ".\n";
    }
}

// Junaid  

/**
 * @brief Changes the status of an existing task.
 *
 * Updates the task's status if the task exists and the new status differs
 * from the current one, then records the change in the activity log.
 *
 * @param projectId The ID of the project containing the task.
 * @param taskId The ID of the task to update.
 * @param newStatus The new status to assign to the task.
 * @return None.
 */
void TaskManagementSystem::changeTaskStatus(int projectId, int taskId, TaskStatus newStatus)
{
    Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found.\n";
        return;
    }

    Task* task = project->findTaskById(taskId);

    if (!task)
    {
        std::cout << "Task with ID " << taskId
                  << " not found in project ID " << projectId << ".\n";
        return;
    }

    const TaskStatus oldStatus = task->getStatus();

    if (oldStatus == newStatus)
    {
        std::cout << "Task already has status "
                  << taskStatusToString(newStatus) << ".\n";
        return;
    }

    task->setStatus(newStatus);
    activityLog_.recordStatusChanged(taskId, oldStatus, newStatus);

    std::cout << "Task with ID " << taskId
              << " status updated from "
              << taskStatusToString(oldStatus)
              << " to "
              << taskStatusToString(newStatus)
              << ".\n";
}

// Junaid 
/**
 * @brief Creates a new user.
 *
 * Validates the provided user information and creates a new user
 * through the UserManager.
 *
 * @param name The name of the user.
 * @param email The email address of the user.
 * @return None.
 */
void TaskManagementSystem::createUser(std::string name, std::string email)
{
    if (isBlank(name))
    {
        std::cout << "User name cannot be empty. User not created.\n";
        return;
    }

    if (isBlank(email))
    {
        std::cout << "User email cannot be empty. User not created.\n";
        return;
    }

    User& created = userManager_.createUser(std::move(name), std::move(email));

    std::cout << "User created successfully. ID = " << created.getId() << "\n";
}

//Junaid 
/**
 * @brief Lists all users in the system.
 *
 * Displays every user in a formatted table including user ID,
 * name, and email address.
 */
void TaskManagementSystem::listUsers() const
{
    const auto users = userManager_.getAllUsers();

    if (users.empty())
    {
        std::cout << "No users found.\n";
        return;
    }

    std::cout << "Users:\n";
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(24) << "Name"
              << "Email\n";
    std::cout << "--------------------------------------------------------------\n";

    for (const User* user : users)
    {
        if (!user) continue;

        std::cout << std::left
                  << std::setw(6) << user->getId()
                  << std::setw(24) << user->getName()
                  << user->getEmail()
                  << "\n";
    }
}

// Junaid 
/**
 * @brief Updates an existing user.
 *
 * Validates the input and updates the specified user's name and email
 * if the user exists.
 *
 * @param userId The ID of the user to update.
 * @param name The new user name.
 * @param email The new user email address.
 * @return None.
 */
void TaskManagementSystem::updateUser(int userId, std::string name, std::string email)
{
    User* existingUser = userManager_.findUserById(userId);

    if (!existingUser)
    {
        std::cout << "User with ID " << userId << " not found. User not updated.\n";
        return;
    }

    if (isBlank(name))
    {
        std::cout << "User name cannot be empty. User not updated.\n";
        return;
    }

    if (isBlank(email))
    {
        std::cout << "User email cannot be empty. User not updated.\n";
        return;
    }

    const bool updated = userManager_.updateUser(userId, std::move(name), std::move(email));

    if (!updated)
    {
        std::cout << "User with ID " << userId << " not found. User not updated.\n";
        return;
    }

    std::cout << "User with ID " << userId << " updated successfully.\n";
}

// Lloyd 
/**
 * @brief Deletes a user from the system.
 *
 * Unassigns the user from any tasks currently assigned to them,
 * then removes the user from the UserManager.
 *
 * @param userId The ID of the user to delete.
 * @return None.
 */
void TaskManagementSystem::deleteUser(int userId)
{
    User* existingUser = userManager_.findUserById(userId);

    if (!existingUser)
    {
        std::cout << "User with ID " << userId << " not found. User not deleted.\n";
        return;
    }

    const auto projects = projectManager_.getAllProjects();

    for (const Project* constProject : projects)
    {
        if (!constProject) continue;

        Project* project = projectManager_.findProjectById(constProject->getId());
        if (!project) continue;

        const auto tasks = project->listTasks();

        for (const Task* constTask : tasks)
        {
            if (!constTask) continue;

            Task* task = project->findTaskById(constTask->getId());
            if (!task) continue;

            const auto assigneeId = task->getAssigneeUserId();
            if (assigneeId.has_value() && assigneeId.value() == userId)
            {
                task->unassign();
            }
        }
    }

    const bool deleted = userManager_.deleteUser(userId);

    if (!deleted)
    {
        std::cout << "User with ID " << userId << " not found. User not deleted.\n";
        return;
    }

    std::cout << "User with ID " << userId << " deleted successfully.\n";
}

// Lloyd 
/**
 * @brief Assigns a task to a user.
 *
 * Validates the specified project, task, and user, then assigns
 * the task to the user and records the change in the activity log.
 *
 * @param projectId The ID of the project containing the task.
 * @param taskId The ID of the task to assign.
 * @param userId The ID of the user who will be assigned to the task.
 * @return None.
 */
void TaskManagementSystem::assignTask(int projectId, int taskId, int userId)
{
    Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found.\n";
        return;
    }

    Task* task = project->findTaskById(taskId);

    if (!task)
    {
        std::cout << "Task with ID " << taskId << " not found.\n";
        return;
    }

    User* user = userManager_.findUserById(userId);

    if (!user)
    {
        std::cout << "User with ID " << userId << " not found.\n";
        return;
    }

    const std::optional<int> oldUserId = task->getAssigneeUserId();

    if (oldUserId.has_value() && oldUserId.value() == userId)
    {
        std::cout << "Task " << taskId << " is already assigned to user " << userId << ".\n";
        return;
    }

    task->assignToUser(userId);
    activityLog_.recordAssignmentChanged(taskId, oldUserId, userId);

    std::cout << "Task " << taskId << " assigned to user " << userId << ".\n";
}

// Lloyd 
/**
 * @brief Removes the current assignee from a task.
 *
 * Validates the specified project and task, unassigns the task,
 * and records the assignment change in the activity log.
 *
 * @param projectId The ID of the project containing the task.
 * @param taskId The ID of the task to unassign.
 * @return None.
 */
void TaskManagementSystem::unassignTask(int projectId, int taskId)
{
    Project* project = projectManager_.findProjectById(projectId);

    if (!project)
    {
        std::cout << "Project with ID " << projectId << " not found.\n";
        return;
    }

    Task* task = project->findTaskById(taskId);

    if (!task)
    {
        std::cout << "Task with ID " << taskId << " not found.\n";
        return;
    }

    const std::optional<int> oldUserId = task->getAssigneeUserId();

    if (!oldUserId.has_value())
    {
        std::cout << "Task " << taskId << " is not assigned to any user.\n";
        return;
    }

    task->unassign();
    activityLog_.recordAssignmentChanged(taskId, oldUserId, std::nullopt);

    std::cout << "Task " << taskId << " unassigned successfully.\n";
}

// Lloyd 
/**
 * @brief Displays all tasks assigned to a specific user.
 *
 * Searches across all projects and prints every task currently assigned
 * to the given user.
 *
 * @param userId The ID of the user whose assigned tasks will be displayed.
 * @return None.
 */
void TaskManagementSystem::viewTasksByUser(int userId) const
{
    const User* user = userManager_.findUserById(userId);

    if (!user)
    {
        std::cout << "User with ID " << userId << " not found.\n";
        return;
    }

    const auto projects = projectManager_.getAllProjects();

    bool found = false;

    for (const Project* project : projects)
    {
        const auto tasks = project->listTasks();

        for (const Task* task : tasks)
        {
            auto assignee = task->getAssigneeUserId();

            if (assignee.has_value() && assignee.value() == userId)
            {
                if (!found)
                {
                    std::cout << "Tasks assigned to user " << userId << ":\n";
                    found = true;
                }

                std::cout << "Project " << project->getId()
                          << " | Task " << task->getId()
                          << " | " << task->getTitle() << "\n";
            }
        }
    }

    if (!found)
    {
        std::cout << "No tasks assigned to this user.\n";
    }
}

// Illa 
/**
 * @brief Filters tasks across all projects.
 *
 * Allows the user to filter tasks by status or priority and displays
 * all matching tasks in a formatted table.
 *
 * @return None.
 */
void TaskManagementSystem::filterTasks()
{
    const auto projects = projectManager_.getAllProjects();

    if (projects.empty())
    {
        std::cout << "No projects found, so there are no tasks to filter.\n";
        return;
    }

    std::cout << "Filter tasks by:\n";
    std::cout << "1) Status\n";
    std::cout << "2) Priority\n";

    const std::optional<int> filterChoice = readIntOrCancel("Choose filter type: ");
    std::cout << "\n";
    if (!filterChoice.has_value())
    {
        return;
    }

    if (filterChoice.value() != 1 && filterChoice.value() != 2)
    {
        std::cout << "Invalid filter choice.\n";
        return;
    }

    std::vector<std::pair<int, const Task*>> matches;

    if (filterChoice.value() == 1)
    {
        std::cout << "Status options:\n";
        std::cout << "1) To Do\n";
        std::cout << "2) In Progress\n";
        std::cout << "3) Done\n";

        const std::optional<int> statusChoice = readIntOrCancel("Choose status: ");
        std::cout << "\n";
        if (!statusChoice.has_value())
        {
            return;
        }

        TaskStatus desiredStatus;

        if (statusChoice.value() == 1)
        {
            desiredStatus = TaskStatus::ToDo;
        }
        else if (statusChoice.value() == 2)
        {
            desiredStatus = TaskStatus::InProgress;
        }
        else if (statusChoice.value() == 3)
        {
            desiredStatus = TaskStatus::Done;
        }
        else
        {
            std::cout << "Invalid status choice.\n";
            return;
        }

        for (const Project* project : projects)
        {
            if (!project) continue;

            for (const Task* task : project->listTasks())
            {
                if (task && task->getStatus() == desiredStatus)
                {
                    matches.push_back({project->getId(), task});
                }
            }
        }

        if (matches.empty())
        {
            std::cout << "No tasks found with status "
                      << taskStatusToString(desiredStatus) << ".\n";
            return;
        }

        std::cout << "Tasks with status " << taskStatusToString(desiredStatus) << ":\n";
    }
    else
    {
        std::cout << "Priority options:\n";
        std::cout << "1) Low\n";
        std::cout << "2) Medium\n";
        std::cout << "3) High\n";

        const std::optional<int> priorityChoice = readIntOrCancel("Choose priority: ");
        if (!priorityChoice.has_value())
        {
            return;
        }

        TaskPriority desiredPriority;

        if (priorityChoice.value() == 1)
        {
            desiredPriority = TaskPriority::Low;
        }
        else if (priorityChoice.value() == 2)
        {
            desiredPriority = TaskPriority::Medium;
        }
        else if (priorityChoice.value() == 3)
        {
            desiredPriority = TaskPriority::High;
        }
        else
        {
            std::cout << "Invalid priority choice.\n";
            return;
        }

        for (const Project* project : projects)
        {
            if (!project) continue;

            for (const Task* task : project->listTasks())
            {
                if (task && task->getPriority() == desiredPriority)
                {
                    matches.push_back({project->getId(), task});
                }
            }
        }

        if (matches.empty())
        {
            std::cout << "No tasks found with priority "
                      << taskPriorityToString(desiredPriority) << ".\n";
            return;
        }

        std::cout << "Tasks with priority " << taskPriorityToString(desiredPriority) << ":\n";
    }

    std::cout << std::left
              << std::setw(10) << "Proj ID"
              << std::setw(8) << "Task ID"
              << std::setw(25) << "Title"
              << std::setw(12) << "Status"
              << std::setw(10) << "Priority"
              << "\n";
    std::cout << "-----------------------------------------------------------------\n";

    for (const auto& entry : matches)
    {
        const int projectId = entry.first;
        const Task* task = entry.second;

        if (!task) continue;

        std::cout << std::left
                  << std::setw(10) << projectId
                  << std::setw(8) << task->getId()
                  << std::setw(25) << task->getTitle()
                  << std::setw(12) << taskStatusToString(task->getStatus())
                  << std::setw(10) << taskPriorityToString(task->getPriority())
                  << "\n";
    }
}

// Illa 
/**
 * @brief Sorts tasks within a selected project.
 *
 * Lets the user choose a project and sort that project's tasks by ID,
 * title, status, or priority, then displays the sorted result.
 *
 * @return None.
 */
void TaskManagementSystem::sortTasks()
{
    const auto projects = projectManager_.getAllProjects();

    if (projects.empty())
    {
        std::cout << "No projects found, so there are no tasks to sort.\n";
        return;
    }

    std::cout << "Available Projects:\n";
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(22) << "Name"
              << "Description\n";
    std::cout << "--------------------------------------------------\n";

    for (const Project* project : projects)
    {
        if (!project) continue;

        std::cout << std::left
                  << std::setw(6) << project->getId()
                  << std::setw(22) << project->getName()
                  << project->getDescription()
                  << "\n";
    }

    std::cout << "\n";

    const std::optional<int> projectId = readIntOrCancel("Project ID to sort tasks in: ");
    std::cout << "\n";
    if (!projectId.has_value())
    {
        return;
    }

    Project* project = projectManager_.findProjectById(projectId.value());

    if (!project)
    {
        std::cout << "Project with ID " << projectId.value() << " not found.\n";
        return;
    }

    const auto tasks = project->listTasks();

    if (tasks.empty())
    {
        std::cout << "There are no tasks in project \"" << project->getName() << "\".\n";
        return;
    }

    std::cout << "Sort by:\n";
    std::cout << "1) Task ID\n";
    std::cout << "2) Title\n";
    std::cout << "3) Status\n";
    std::cout << "4) Priority\n";

    const std::optional<int> sortChoice = readIntOrCancel("Choose sort field: ");
    std::cout << "\n";
    if (!sortChoice.has_value())
    {
        return;
    }

    if (sortChoice.value() < 1 || sortChoice.value() > 4)
    {
        std::cout << "Invalid sort choice.\n";
        return;
    }

    std::vector<const Task*> sortedTasks = tasks;

    auto statusRank = [](TaskStatus status) -> int
    {
        if (status == TaskStatus::ToDo) return 1;
        if (status == TaskStatus::InProgress) return 2;
        return 3;
    };

    auto priorityRank = [](TaskPriority priority) -> int
    {
        if (priority == TaskPriority::Low) return 1;
        if (priority == TaskPriority::Medium) return 2;
        return 3;
    };

    for (std::size_t i = 0; i < sortedTasks.size(); ++i)
    {
        std::size_t bestIndex = i;

        for (std::size_t j = i + 1; j < sortedTasks.size(); ++j)
        {
            const Task* lhs = sortedTasks[j];
            const Task* rhs = sortedTasks[bestIndex];

            if (!lhs || !rhs) continue;

            bool shouldComeFirst = false;

            if (sortChoice.value() == 1)
            {
                shouldComeFirst = lhs->getId() < rhs->getId();
            }
            else if (sortChoice.value() == 2)
            {
                shouldComeFirst = lhs->getTitle() < rhs->getTitle();
            }
            else if (sortChoice.value() == 3)
            {
                const int lhsRank = statusRank(lhs->getStatus());
                const int rhsRank = statusRank(rhs->getStatus());

                if (lhsRank < rhsRank)
                {
                    shouldComeFirst = true;
                }
                else if (lhsRank == rhsRank)
                {
                    shouldComeFirst = lhs->getId() < rhs->getId();
                }
            }
            else if (sortChoice.value() == 4)
            {
                const int lhsRank = priorityRank(lhs->getPriority());
                const int rhsRank = priorityRank(rhs->getPriority());

                if (lhsRank < rhsRank)
                {
                    shouldComeFirst = true;
                }
                else if (lhsRank == rhsRank)
                {
                    shouldComeFirst = lhs->getId() < rhs->getId();
                }
            }

            if (shouldComeFirst)
            {
                bestIndex = j;
            }
        }

        if (bestIndex != i)
        {
            const Task* temp = sortedTasks[i];
            sortedTasks[i] = sortedTasks[bestIndex];
            sortedTasks[bestIndex] = temp;
        }
    }

    std::cout << "Sorted tasks in project \"" << project->getName() << "\":\n";

    if (sortChoice.value() == 1)
    {
        std::cout << std::left
                << std::setw(8) << "Task ID"
                << std::setw(25) << "Title"
                << "\n";
        std::cout << "---------------------------------\n";

        for (const Task* task : sortedTasks)
        {
            if (!task) continue;

            std::cout << std::left
                    << std::setw(8) << task->getId()
                    << std::setw(25) << task->getTitle()
                    << "\n";
        }
    }
    else if (sortChoice.value() == 2)
    {
        std::cout << std::left
                << std::setw(25) << "Title"
                << std::setw(8) << "Task ID"
                << "\n";
        std::cout << "---------------------------------\n";

        for (const Task* task : sortedTasks)
        {
            if (!task) continue;

            std::cout << std::left
                    << std::setw(25) << task->getTitle()
                    << std::setw(8) << task->getId()
                    << "\n";
        }
    }
    else if (sortChoice.value() == 3)
    {
        std::cout << std::left
                << std::setw(15) << "Status"
                << std::setw(8) << "Task ID"
                << std::setw(25) << "Title"
                << "\n";
        std::cout << "------------------------------------------------\n";

        for (const Task* task : sortedTasks)
        {
            if (!task) continue;

            std::cout << std::left
                    << std::setw(15) << taskStatusToString(task->getStatus())
                    << std::setw(8) << task->getId()
                    << std::setw(25) << task->getTitle()
                    << "\n";
        }
    }
    else if (sortChoice.value() == 4)
    {
        std::cout << std::left
                << std::setw(12) << "Priority"
                << std::setw(8) << "Task ID"
                << std::setw(25) << "Title"
                << "\n";
        std::cout << "---------------------------------------------\n";

        for (const Task* task : sortedTasks)
        {
            if (!task) continue;

            std::cout << std::left
                    << std::setw(12) << taskPriorityToString(task->getPriority())
                    << std::setw(8) << task->getId()
                    << std::setw(25) << task->getTitle()
                    << "\n";
        }
    }
}

// Illia 
/**
 * @brief Displays all activity log entries.
 *
 * Prints every activity log entry currently stored in the system.
 *
 * @return None.
 */
void TaskManagementSystem::viewActivityLogAll() const
{
    const auto entries = activityLog_.getAllEntries();

    if (entries.empty())
    {
        std::cout << "No activity log entries found.\n";
        return;
    }

    std::cout << "Activity Log (All Entries)\n";
    std::cout << "--------------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(8) << "Log ID"
              << std::setw(10) << "Task ID"
              << std::setw(10) << "Proj ID"
              << "Message\n";
    std::cout << "--------------------------------------------------------------------------\n";

    for (const ActivityLogEntry& entry : entries)
    {
        std::string taskIdText = "None";
        if (entry.getTaskId().has_value())
        {
            taskIdText = std::to_string(entry.getTaskId().value());
        }

        std::string projectIdText = "None";
        if (entry.getProjectId().has_value())
        {
            projectIdText = std::to_string(entry.getProjectId().value());
        }

        std::cout << std::left
                  << std::setw(8) << entry.getId()
                  << std::setw(10) << taskIdText
                  << std::setw(10) << projectIdText
                  << entry.getMessage()
                  << "\n";
    }
}

// Illia 
/**
 * @brief Displays activity log entries for a specific task.
 *
 * Prints all activity log entries associated with the given task ID.
 *
 * @param taskId The ID of the task whose activity log entries will be displayed.
 * @return None.
 */
void TaskManagementSystem::viewActivityLogForTask(int taskId) const
{
    const auto entries = activityLog_.getEntriesForTask(taskId);

    if (entries.empty())
    {
        std::cout << "No activity log entries found for task ID " << taskId << ".\n";
        return;
    }

    std::cout << "Activity Log for Task ID " << taskId << "\n";
    std::cout << "---------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(8) << "Log ID"
              << std::setw(10) << "Proj ID"
              << "Message\n";
    std::cout << "---------------------------------------------------------------\n";

    for (const ActivityLogEntry& entry : entries)
    {
        std::string projectIdText = "None";
        if (entry.getProjectId().has_value())
        {
            projectIdText = std::to_string(entry.getProjectId().value());
        }

        std::cout << std::left
                  << std::setw(8) << entry.getId()
                  << std::setw(10) << projectIdText
                  << entry.getMessage()
                  << "\n";
    }
}

// Illia 
/**
 * @brief Generates and displays a summary report.
 *
 * Requests a summary report from the ReportService using the current
 * projects, users, and current date, then prints the report.
 *
 * @return None.
 */
void TaskManagementSystem::generateSummaryReport() const
{
    const auto projects = projectManager_.getAllProjects();
    const auto users = userManager_.getAllUsers();

    const auto now = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
    SummaryReport report = reportService_.generateSummary(projects, users, now);

    std::cout << report.toString();
}