#include "apc.h"

int main(int argc, char *argv[])
{
    Exp expr;

    if (validate(argc, argv, &expr))
    {
        printf(RED "validation failed\n" RESET);
        return FAILURE;
    }

    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *head3 = NULL, *tail3 = NULL;

    // inserting operand1
    for (int i = 0; expr.operand1[i] != '\0'; i++)
    {
        Insert_last(&head1, &tail1, expr.operand1[i] - '0');
    }

    // inserting operand2
    for (int i = 0; expr.operand2[i] != '\0'; i++)
    {
        Insert_last(&head2, &tail2, expr.operand2[i] - '0');
    }

    switch (expr.ch)
    {
    case '+':
    {
        int sign = 1;

        if (expr.sign1 == expr.sign2)
        {
            addition(tail1, tail2, &head3, &tail3);
            sign = expr.sign1;
        }
        else
        {
            int cmp = compare_list(head1, head2);

            if (cmp == 0)
            {
                Insert_last(&head3, &tail3, 0);
                sign = 1;
            }
            else if (cmp > 0)
            {
                subtraction(tail1, tail2, &head3, &tail3);
                sign = expr.sign1;
            }
            else
            {
                subtraction(tail2, tail1, &head3, &tail3);
                sign = expr.sign2;
            }
        }

        // printing linked list representation
        printf(BLUE "Addition result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_list(head3, &expr);

        // fetching and printing the actual result
        printf(BLUE "Addition result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_result(head3);

        break;
    }

    case '-':
    {
        int sign = 1;
        int cmp = compare_list(head1, head2);

        if (expr.sign1 != expr.sign2)
        {
            addition(tail1, tail2, &head3, &tail3);
            sign = expr.sign1;
        }
        else
        {
            if (cmp == 0)
            {
                Insert_last(&head3, &tail3, 0);
                sign = 1;
            }
            else if (cmp > 0)
            {
                subtraction(tail1, tail2, &head3, &tail3);
                sign = expr.sign1;
            }
            else
            {
                subtraction(tail2, tail1, &head3, &tail3);
                sign = -expr.sign1;
            }
        }

        // printing linked list representation
        printf(BLUE "Subtraction result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_list(head3, &expr);

        // fetching and printing the actual result
        printf(BLUE "Subtraction result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_result(head3);

        break;
    }

    case 'x':
    case '*':
    {
        multiplication(tail1, tail2, &head3, &tail3);

        int sign = expr.sign1 * expr.sign2;

        // printing linked list representation
        printf(BLUE "Multiplication result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_list(head3, &expr);

        // fetching and printing the actual result
        printf(BLUE "Multiplication result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_result(head3);

        break;
    }

    case '/':
    {
        if (division(head1, head2, &head3, &tail3) == FAILURE)
        {
            printf(RED "Division by zero\n" RESET);
            break;
        }

        int sign = expr.sign1 * expr.sign2;

        // printing linked list representation
        printf(BLUE "Division result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_list(head3, &expr);

        // fetching and printing the actual result
        printf(BLUE "Division result = " RESET);

        if (sign == -1 &&
            !(head3->data == 0 && head3->next == NULL))
        {
            printf("-");
        }

        print_result(head3);

        break;
    }
    }

    return SUCCESS;
}

// fetching result from dlist and printing as a number
void print_result(Dlist *head)
{
    // checking whether result list is empty
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    // skipping leading zeros
    while (head->data == 0 && head->next != NULL)
    {
        head = head->next;
    }

    // fetching and printing each digit
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}