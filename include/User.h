// include/User.h
#ifndef USER_H
#define USER_H

#include <string>

/**
 * @file User.h
 * @brief Declares the User class.
 *
 * The User class represents a person in the task management system.
 * Users can be assigned to tasks and are managed by the UserManager.
 */

/**
 * @class User
 * @brief Represents a user who can be assigned tasks.
 *
 * Users are owned and managed by the UserManager class
 * (stored internally using std::unique_ptr).
 *
 * Tasks reference users by storing the user ID instead of holding
 * a pointer to a User object to avoid ownership cycles.
 */
class User
{
public:

    /**
     * @brief Constructs a User object.
     *
     * The user ID is assigned by the UserManager that owns the user.
     *
     * @param id Unique identifier of the user.
     * @param name Name of the user.
     * @param email Email address of the user.
     */
    User(int id, std::string name, std::string email);

    /**
     * @brief Returns the user ID.
     *
     * @return Unique identifier of the user.
     */
    int getId() const;

    /**
     * @brief Returns the user name.
     *
     * @return Name of the user.
     */
    const std::string& getName() const;

    /**
     * @brief Returns the user email.
     *
     * @return Email address of the user.
     */
    const std::string& getEmail() const;

    /**
     * @brief Sets the user name.
     *
     * @param name New name for the user.
     */
    void setName(std::string name);

    /**
     * @brief Sets the user email.
     *
     * @param email New email for the user.
     */
    void setEmail(std::string email);

private:
    
    /** Unique identifier of the user. */
    int id_;

    /** User display name. */
    std::string name_;       

    /** Optional email (can be empty). */
    std::string email_;      
};

#endif