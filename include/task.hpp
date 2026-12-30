#pragma once

#include "math.hpp"

enum class Operation : unsigned char
{
    None,
    Add,
    Subtract,
    Multiply,
    Divide,
    Power,
    Factorial,
};

struct Task
{
    int a;
    int b;
    Operation operation;
    int result;
    math::OperationResult status;
};

enum class ParseStatus : unsigned char
{
    Success,
    Error,
    Help,
};