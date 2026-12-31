#pragma once
#include <stdexcept>

class AppError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class BadRequest : public AppError {
public:
    BadRequest() : AppError("Bad Request") {}
};

class NotFound : public AppError {
public:
    NotFound() : AppError("Not Found") {}
};

class PermissionDenied : public AppError {
public:
    PermissionDenied() : AppError("Permission Denied") {}
};
