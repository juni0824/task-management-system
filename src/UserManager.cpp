/**
 * @file UserManager.cpp
 * @brief Implements the UserManager class.
 *
 * This file contains the implementation of the UserManager class
 * defined in UserManager.h. UserManager owns and manages the
 * collection of User objects in the system, including creation,
 * deletion, updating, lookup, and listing operations.
 */

#include "UserManager.h"
#include <algorithm>
#include <utility>

/**
 * @brief Constructs a UserManager object.
 *
 * Initializes the internal user collection and prepares
 * unique user ID generation starting from 1.
 */
UserManager::UserManager()
    : users_(), nextUserId_(1)
{
}

/**
 * @brief Creates a new user.
 *
 * Constructs a new User object with the next available ID,
 * stores it in the manager, and returns a reference to it.
 *
 * @param name Name of the user.
 * @param email Email address of the user.
 * @return Reference to the newly created user.
 */
User& UserManager::createUser(std::string name, std::string email)
{
    auto user = std::make_unique<User>(nextUserId_, std::move(name), std::move(email));
    ++nextUserId_;

    users_.push_back(std::move(user));
    return *users_.back();
}

/**
 * @brief Creates a new user with an explicit ID.
 *
 * This function is mainly used when reconstructing users
 * from saved persistent data during loading.
 *
 * @param userId Explicit ID to assign to the user.
 * @param name Name of the user.
 * @param email Email address of the user.
 * @return Reference to the newly created user.
 */
User& UserManager::createUserWithId(int userId, std::string name, std::string email)
{
    auto user = std::make_unique<User>(userId, std::move(name), std::move(email));
    users_.push_back(std::move(user));

    if (userId >= nextUserId_)
    {
        nextUserId_ = userId + 1;
    }

    return *users_.back();
}

/**
 * @brief Updates an existing user's name and email.
 *
 * @param userId Unique identifier of the user to update.
 * @param name New user name.
 * @param email New user email address.
 * @return True if the user was found and updated, false otherwise.
 */
bool UserManager::updateUser(int userId, std::string name, std::string email)
{
    User* user = findUserById(userId);
    if (!user)
    {
        return false;
    }

    user->setName(std::move(name));
    user->setEmail(std::move(email));
    return true;
}

/**
 * @brief Deletes a user by ID.
 *
 * Searches the internal collection and removes the matching
 * user if found.
 *
 * @param userId Unique identifier of the user to delete.
 * @return True if the user was deleted, false otherwise.
 */
bool UserManager::deleteUser(int userId)
{
    const auto oldSize = users_.size();

    users_.erase(
        std::remove_if(users_.begin(), users_.end(),
            [userId](const std::unique_ptr<User>& user)
            {
                return user && user->getId() == userId;
            }),
        users_.end());

    return users_.size() != oldSize;
}

/**
 * @brief Finds a user by ID.
 *
 * @param userId Unique identifier of the user.
 * @return Pointer to the found user, or nullptr if not found.
 */
User* UserManager::findUserById(int userId)
{
    for (auto& user : users_)
    {
        if (user && user->getId() == userId)
        {
            return user.get();
        }
    }
    return nullptr;
}

/**
 * @brief Finds a user by ID.
 *
 * Const overload for read-only access.
 *
 * @param userId Unique identifier of the user.
 * @return Pointer to the found user, or nullptr if not found.
 */
const User* UserManager::findUserById(int userId) const
{
    for (const auto& user : users_)
    {
        if (user && user->getId() == userId)
        {
            return user.get();
        }
    }
    return nullptr;
}

/**
 * @brief Retrieves all users managed by the system.
 *
 * Returns a vector of non-owning pointers to the stored users.
 *
 * @return Vector of pointers to all users.
 */
std::vector<const User*> UserManager::getAllUsers() const
{
    std::vector<const User*> result;
    result.reserve(users_.size());

    for (const auto& user : users_)
    {
        if (user)
        {
            result.push_back(user.get());
        }
    }

    return result;
}