#include "apc.h"
#include<stdio.h>

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    // Compare both numbers to decide subtraction order
	int flag = list_compare(*head1, *tail1, *head2, *tail2);

    // If both numbers are equal, result is zero
    if (flag == 0)
    {
        if (insert_at_first(headR, tailR, 0) == FAILURE)
        {
            return FAILURE;
        }
        return SUCCESS;
    }

    // Flag to indicate negative result
    int sign_ans = 0;
    
    // If first number is smaller, swap lists and mark negative sign
    if (flag == -1)
    {
        sign_ans = 1;

        // Swap head and tail pointers of both numbers
        Dlist *tmpH = *head1;
        Dlist *tmpT = *tail1;

        *head1 = *head2;
        *tail1 = *tail2;

        *head2 = tmpH;
        *tail2 = tmpT;
    }

    // Initialize borrow for subtraction
    int borrow = 0;

    // Start subtraction from the least significant digits
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    // Loop until both lists are completely processed
    while (temp1 != NULL || temp2 != NULL)
    {
        // Get digit from first list or 0 if list is exhausted
        int digit1 = (temp1 != NULL) ? temp1->data : 0;

        // Get digit from second list or 0 if list is exhausted
        int digit2 = (temp2 != NULL) ? temp2->data : 0;

        // Apply previous borrow if exists
        if (borrow)
        {
            digit1 -= borrow;
            borrow = 0;
        }

        // Check if borrow is required for current subtraction
        if (digit1 < digit2)
        {
            borrow = 1;
            digit1 += 10;
        }

        // Perform digit-wise subtraction
        int sub = digit1 - digit2;

        // Insert the result digit at the beginning of result list
        if (insert_at_first(headR, tailR, sub) == FAILURE)
        {
            return FAILURE;
        }

        // Move to previous node in first list
        if (temp1)
        {
            temp1 = temp1->prev;
        }

        // Move to previous node in second list
        if (temp2)
        {
            temp2 = temp2->prev;
        }
    }

    // Remove leading zeros from the result list
    remove_leading_zeros(headR, tailR);

    // Return special value if result is negative
    if (sign_ans)
    {
        return 1;
    }

    // Return success for positive result
    return SUCCESS;
}
