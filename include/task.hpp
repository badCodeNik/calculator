#pragma once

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
    bool status;
};

enum class ParseStatus : unsigned char
{
    Success,
    Error,
    Help,
};