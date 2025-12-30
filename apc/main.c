/*
Name        : S. SRI HEMAMBICA
Date        : 18-12-2025
Project     : APC (Arbitrary Precision Calculator)

Description :
This project implements an Arbitrary Precision Calculator in C
to perform arithmetic operations on very large integers that
cannot be handled using built-in data types.

Operations Supported :
    • Addition
    • Subtraction
    • Multiplication
    • Division

The program uses linked lists to store digits of numbers,
supports positive and negative operands, accepts inputs
through command-line arguments, and performs necessary
validations for operators and input formats.
*/



#include "apc.h"
#include<stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Usage: ./apc <number1> <operator> <number2>\n");
        printf("Example: ./apc 123 + 456\n");
        return 0;
    }

    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    char operator = argv[2][0];//2nd string 0 th char

    switch (operator)
    {
        case '+':
        {
            int sign1 = 1, sign2 = 1;

            if (argv[1][0] == '-')
            {
                sign1 = -1;
                argv[1]++;
            }
            if (argv[1][0] == '+')
            {
                sign1 = 1;
                argv[1]++;
            }
            if (argv[3][0] == '-')
            {
                sign2 = -1;
                argv[3]++;
            }
            if (argv[3][0] == '+')
            {
                sign2 = 1;
                argv[3]++;
            }

            if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) != SUCCESS)
            {
                printf("Failed in performing addition\n");
                return 0;
            }

            printf("Addition is done successfully !!\n");
            printf("Result:\n");

            if (sign1 == sign2) // same signs → add
            {
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                if (sign1 == -1) printf("-");
                printlist(headR);
            }
            else // different signs → subtract
            {
                int cmp = list_compare(head1, tail1, head2, tail2);
                if (cmp >= 0)
                {
                    subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                    if (sign1 == -1) printf("-");
                }
                else
                {
                    subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                    if (sign2 == -1) printf("-");
                }
                printlist(headR);
            }
            return 0;
        }

        case '-':
        {
            int sign1 = 1, sign2 = 1;

            if (argv[1][0] == '-')
            {
                sign1 = -1;
                argv[1]++;
            }
            if (argv[3][0] == '-')
            {
                sign2 = -1;
                argv[3]++;
            }

            if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
            {
                printf("Failed in performing subtraction\n");
                return 0;
            }

            int result_sign = 1;
            if (sign1 != sign2) // different signs → addition
            {
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                if (sign1 == -1) result_sign = -1;
            }
            else // same signs → subtraction
            {
                int cmp = list_compare(head1, tail1, head2, tail2);
                if (cmp >= 0)
                {
                    subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                    if (sign1 == -1) result_sign = -1;
                }
                else
                {
                    subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                    if (sign1 == 1) result_sign = -1;
                }
            }

            printf("Subtraction is done successfully !!\n");
            printf("Result:\n");
            if (result_sign == -1) printf("-");
            printlist(headR);
            return 0;
        }

        case 'x':
        {
            int sign1 = 1, sign2 = 1;

            if (argv[1][0] == '-')
            {
                sign1 = -1;
                argv[1]++;
            }
            if (argv[3][0] == '-')
            {
                sign2 = -1;
                argv[3]++;
            }

            if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
            {
                printf("Failed in multiplication\n");
                return 0;
            }

            int result_sign = (sign1 * sign2 == -1) ? -1 : 1; // negative if exactly one operand is negative

            multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);

            printf("Multiplication done successfully !!\n");
            printf("Result:\n");
            if (result_sign == -1) printf("-");
            printlist(headR);
            return 0;
        }

        case '/':
        {
            int sign1 = 1, sign2 = 1;

            if (argv[1][0] == '-')
            {
                sign1 = -1;
                argv[1]++;
            }
            if (argv[3][0] == '-')
            {
                sign2 = -1;
                argv[3]++;
            }

            if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
            {
                printf("Failed in division\n");
                return 0;
            }

            int result_sign = (sign1 * sign2 == -1) ? -1 : 1;

            int div_status = division(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            if (div_status == FAILURE)
            {
                printf("Division failed\n");
                return 0;
            }

            printf("Division done successfully !!\n");
            printf("Result:\n");
            if (result_sign == -1) printf("-");
            printlist(headR);
            return 0;
        }

        default:
            printf("Invalid Input!! Try again...\n");
    }

    return 0;
}
