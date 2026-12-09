/** @file
 *  @brief Иерархия исключений программы
 */
#pragma once
#include <stdexcept>
#include <string>
struct ProgramError : std::runtime_error { using std::runtime_error::runtime_error; };
struct IOError      : ProgramError { using ProgramError::ProgramError; };
struct NetworkError : ProgramError { using ProgramError::ProgramError; };
struct AuthError    : ProgramError { using ProgramError::ProgramError; };
