#include "application.hpp"
#include "math.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <errno.h>
#include <getopt.h>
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
    static const option longOptions[] = {
        {"help", no_argument, nullptr, 'h'},
        {nullptr, 0, nullptr, 0},
    };
    int optionCode;
    const char* secondNumber{nullptr};

    bool hasA{};
    bool hasOperation{};

    opterr = 0;
    while ((optionCode = getopt_long(argc, argv, "a:b:o:h", longOptions, nullptr)) != -1)
    {
        switch (optionCode)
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
           "  -h, --help    Show help\n"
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
        task.status = math::OperationResult::InvalidOperand;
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
    switch (task.status)
    {
    case math::OperationResult::Success:
        printf("Result: %d\n", task.result);
        break;

    case math::OperationResult::DivisionByZero:
        fprintf(stderr, "Error: division by zero\n");
        break;

    case math::OperationResult::Overflow:
        fprintf(stderr, "Error: integer overflow\n");
        break;

    case math::OperationResult::InvalidOperand:
        fprintf(stderr, "Error: invalid operand\n");
        break;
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
        fprintf(stderr, "Invalid arguments\n");
        printHelp();
        return EXIT_FAILURE;
    case ParseStatus::Help:
        printHelp();
        return EXIT_SUCCESS;
    }

    makeCalculate(task);
    printResult(task);
    return task.status == math::OperationResult::Success ? EXIT_SUCCESS : EXIT_FAILURE;
}
