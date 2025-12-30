#include "apc.h"
#include <stdio.h>
#include <stdlib.h>

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    // Check for division by zero
    if (*head2 == NULL || ((*head2)->data == 0 && (*head2)->next == NULL))
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    // If dividend is smaller than divisor, quotient is 0
    if (list_compare(*head1, *tail1, *head2, *tail2) < 0)
    {
        insert_at_last(headR, tailR, 0);
        return SUCCESS;
    }

    // Copy dividend into a temporary list
    Dlist *tempH = NULL, *tempT = NULL;
    Dlist *cur = *head1;

    while (cur)
    {
        insert_at_last(&tempH, &tempT, cur->data);
        cur = cur->next;
    }

    // Counter to store quotient value
    int count = 0;

    // Perform division using repeated subtraction
    while (list_compare(tempH, tempT, *head2, *tail2) >= 0)
    {
        // Lists to store subtraction result
        Dlist *resH = NULL, *resT = NULL;

        // Subtract divisor from temporary dividend
        subtraction(&tempH, &tempT, head2, tail2, &resH, &resT);

        // Remove leading zeros from subtraction result
        remove_leading_zeros(&resH, &resT);

        // Free old temporary list memory
        while (tempH)
        {
            Dlist *tmp = tempH;
            tempH = tempH->next;
            free(tmp);
        }

        // Update temporary list with new subtraction result
        tempH = resH;
        tempT = resT;

        // Increment quotient count
        count++;
    }

    // Store quotient value in result list
    if (count == 0)
    {
        insert_at_last(headR, tailR, 0);
    }
    else
    {
        // Convert quotient integer into list form
        while (count)
        {
            insert_at_first(headR, tailR, count % 10);
            count /= 10;
        }
    }

    // Return success after division
    return SUCCESS;
}
