// include/UserManager.h
#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "User.h"
#include <memory>
#include <string>
#include <vector>

/**
 * @file UserManager.h
 * @brief Declares the UserManager class.
 *
 * The UserManager class is responsible for creating, storing,
 * updating, deleting, and retrieving User objects within the system.
 */

/**
 * @class UserManager
 * @brief Manages all users in the system.
 *
 * UserManager owns all User objects using std::unique_ptr and
 * provides operations for creating, updating, deleting, and
 * searching users.
 *
 * This class acts as the central storage and management component
 * for users and is typically used by the TaskManagementSystem
 * controller.
 */
class UserManager
{
public:

    /**
     * @brief Constructs a UserManager object.
     *
     * Initializes the internal storage and prepares the manager
     * to generate unique user IDs.
     */
    UserManager();

    /**
     * @brief Creates a new user.
     *
     * @param name Name of the user.
     * @param email Email address of the user.
     * @return Reference to the created user.
     */
    User& createUser(std::string name, std::string email);

    /**
     * @brief Creates a new user with a specified ID.
     *
     * This function is mainly useful when reconstructing users
     * from saved persistent data.
     *
     * @param userId Unique identifier for the user.
     * @param name Name of the user.
     * @param email Email address of the user.
     * @return Reference to the created user.
     */
    User& createUserWithId(int userId, std::string name, std::string email);

    /**
     * @brief Updates an existing user.
     *
     * @param userId Unique identifier of the user.
     * @param name New user name.
     * @param email New user email address.
     * @return True if the user was updated, false otherwise.
     */
    bool updateUser(int userId, std::string name, std::string email);

    /**
     * @brief Deletes a user.
     *
     * @param userId Unique identifier of the user.
     * @return True if the user was deleted, false otherwise.
     */
    bool deleteUser(int userId);

    /**
     * @brief Finds a user by ID.
     *
     * @param userId Unique identifier of the user.
     * @return Pointer to the found user, or nullptr if not found.
     */
    User* findUserById(int userId);

    /**
     * @brief Finds a user by ID (const version).
     *
     * @param userId Unique identifier of the user.
     * @return Pointer to the found user, or nullptr if not found.
     */
    const User* findUserById(int userId) const;

    /**
     * @brief Retrieves all users.
     *
     * @return Vector of pointers to all users.
     */
    std::vector<const User*> getAllUsers() const;

private:
    /** Container storing all users owned by the manager. */
    std::vector<std::unique_ptr<User>> users_;

    /** Next user ID to assign for newly created users. */
    int nextUserId_;
};

#endif