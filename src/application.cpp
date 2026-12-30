#include "application.hpp"
#include "math.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <errno.h>
#include <limits.h>
#include <unistd.h>
static bool parseOperation(const char* input, Operation& result)
{
    if (strcmp(input, "add") == 0)
    {
        result = Operation::Add;
        return true;
    }

    if (strcmp(input, "sub") == 0)
    {
        result = Operation::Subtract;
        return true;
    }

    if (strcmp(input, "mul") == 0)
    {
        result = Operation::Multiply;
        return true;
    }

    if (strcmp(input, "div") == 0)
    {
        result = Operation::Divide;
        return true;
    }

    if (strcmp(input, "fact") == 0)
    {
        result = Operation::Factorial;
        return true;
    }

    if (strcmp(input, "pow") == 0)
    {
        result = Operation::Power;
        return true;
    }

    return false;
}
bool parseInt(const char* input, int& result)
{
    errno = 0;
    char* end{nullptr};
    const long number = strtol(input, &end, 10);

    if (end == input)
    {
        return false;
    }

    if (*end != '\0')
    {
        return false;
    }

    if (errno == ERANGE)
    {
        return false;
    }

    if (number > INT_MAX || number < INT_MIN)
    {
        return false;
    }

    result = static_cast<int>(number);
    return true;
}

ParseStatus makeTask(int argc, char* argv[], Task& task)
{
    int option;
    const char* secondNumber{nullptr};

    bool hasA{};
    bool hasOperation{};

    while ((option = getopt(argc, argv, "a:b:o:h")) != -1)
    {
        switch (option)
        {
        case 'a':
            if (!parseInt(optarg, task.a))
            {
                return ParseStatus::Error;
            }
            hasA = true;
            break;
        case 'b':
            secondNumber = optarg;
            break;
        case 'o':
            if (!parseOperation(optarg, task.operation))
            {
                return ParseStatus::Error;
            }
            hasOperation = true;
            break;
        case 'h':
            return ParseStatus::Help;
        default:
            printf("There must have been a mistake");
            return ParseStatus::Error;
        }
    }

    if (optind != argc)
    {
        return ParseStatus::Error;
    }

    if (!hasA || !hasOperation)
    {
        return ParseStatus::Error;
    }

    if (task.operation != Operation::Factorial)
    {
        if (secondNumber == nullptr)
        {
            return ParseStatus::Error;
        }

        if (!parseInt(secondNumber, task.b))
        {
            return ParseStatus::Error;
        }
    }

    return ParseStatus::Success;
}

void printHelp()
{
    printf("Usage: calculator -a <int> -b <int> -o <operation>\n"
           "\n"
           "Options:\n"
           "  -a    First number\n"
           "  -b    Second number (optional for factorial)\n"
           "  -o    Operation: add, sub, mul, div, pow, fact\n"
           "  -h    Show help\n"
           "\n"
           "Examples:\n"
           "  calculator -a 10 -b 20 -o add\n"
           "  calculator -a 5 -o fact\n");
}

void makeCalculate(Task& task)
{
    switch (task.operation)
    {
    case Operation::None:
        task.status = false;
        break;
    case Operation::Add:
        task.status = math::add(task.a, task.b, task.result);
        break;
    case Operation::Subtract:
        task.status = math::subtract(task.a, task.b, task.result);
        break;
    case Operation::Multiply:
        task.status = math::multiply(task.a, task.b, task.result);
        break;
    case Operation::Divide:
        task.status = math::divide(task.a, task.b, task.result);
        break;
    case Operation::Power:
        task.status = math::power(task.a, task.b, task.result);
        break;
    case Operation::Factorial:
        task.status = math::factorial(task.a, task.result);
        break;
    }
}

void printResult(const Task& task)
{
    if (task.status)
    {
        printf("Result: %d\n", task.result);
    }
    else
    {
        fprintf(stderr, "Something went wrong, try again, or add -h to get instructions \n");
    }
}

int applicationRun(int argc, char* argv[])
{
    Task task{};
    const ParseStatus parseStatus = makeTask(argc, argv, task);

    switch (parseStatus)
    {
    case ParseStatus::Success:
        break;
    case ParseStatus::Error:
        printf("Invalid arguments\n");
        printHelp();
        return EXIT_FAILURE;
    case ParseStatus::Help:
        printHelp();
        return EXIT_SUCCESS;
    }

    makeCalculate(task);
    printResult(task);
    return task.status ? EXIT_SUCCESS : EXIT_FAILURE;
}