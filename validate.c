#include "apc.h"

Status validate(int argc, char *argv[], Exp *expr)
{
    if(argc != 4)
    {
        printf(RED"INVALID ARGUMENT COUNT\n"RESET);
        printf(YELLOW"Usage : ./APC.out operand1 operator operand2\n"RESET);
        return FAILURE;
    }

    if(check_is_digits(argv[1]) == FAILURE)
    {
        printf(RED"INVALID OPERAND1\n"RESET);
        return FAILURE;
    }

    if(check_is_digits(argv[3]) == FAILURE)
    {
        printf(RED"INVALID OPERAND2\n"RESET);
        return FAILURE;
    }

    if(validate_operator(argv[2]) == FAILURE)
    {
        printf(RED"INVALID OPERATOR\n"RESET);
        return FAILURE;
    }

    expr->sign1 = 1;
    expr->sign2 = 1;

    expr->operand1 = argv[1];
    expr->operand2 = argv[3];

    if(argv[1][0] == '-')
        expr->sign1 = -1;

    if(argv[3][0] == '-')
        expr->sign2 = -1;

    if(argv[1][0] == '-' || argv[1][0] == '+')
        expr->operand1++;

    if(argv[3][0] == '-' || argv[3][0] == '+')
        expr->operand2++;

    expr->ch = argv[2][0];

    return SUCCESS;
}

Status check_is_digits(char *op)
{
    int i = 0;

    if(op[i] == '+' || op[i] == '-')
        i++;

    if(op[i] == '\0')
        return FAILURE;

    for( ; op[i] != '\0'; i++)
    {
        if(op[i] < '0' || op[i] > '9')
            return FAILURE;
    }

    return SUCCESS;
}

Status validate_operator(char *op)
{
    if(strlen(op) != 1)
        return FAILURE;

    if(op[0] != '+' && op[0] != '-' && op[0] != 'x' && op[0] != '*' && op[0] != '/')
        return FAILURE;

    return SUCCESS;
}
