/**
 * @file User.cpp
 * @brief Implements the User class.
 *
 * This file contains the implementation of the User class defined in
 * User.h. The User class stores basic user information including the
 * unique user ID, name, and email address.
 *
 * Business logic or validation related to users is typically handled
 * by higher-level components such as UserManager or
 * TaskManagementSystem.
 */

#include "User.h"
#include <utility>

/**
 * @brief Constructs a User object.
 *
 * Initializes the user with a unique identifier, name,
 * and email address.
 *
 * @param id Unique identifier of the user.
 * @param name Name of the user.
 * @param email Email address of the user.
 */
User::User(int id, std::string name, std::string email)
    : id_(id), name_(std::move(name)), email_(std::move(email))
{
}

/**
 * @brief Returns the user ID.
 *
 * @return Unique identifier of the user.
 */
int User::getId() const
{
    return id_;
}

/**
 * @brief Returns the user name.
 *
 * @return Name of the user.
 */
const std::string& User::getName() const
{
    return name_;
}

/**
 * @brief Returns the user email address.
 *
 * @return Email address of the user.
 */
const std::string& User::getEmail() const
{
    return email_;
}

/**
 * @brief Sets the user name.
 *
 * @param name New name for the user.
 */
void User::setName(std::string name)
{
    name_ = std::move(name);
}

/**
 * @brief Sets the user email address.
 *
 * @param email New email address for the user.
 */
void User::setEmail(std::string email)
{
    email_ = std::move(email);
}