#include "apc.h"
#include <stdio.h>

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    // Pointer to traverse second number from least significant digit
    Dlist *t2 = *tail2;

    // Position counter for shifting partial products
    int pos = 0;

    // Initialize result list with value 0 
    insert_at_last(headR, tailR, 0);

    // Loop through each digit of second number
    while (t2)
    {
        // Initialize carry for current multiplication
        int carry = 0;

        // Pointer to traverse first number from least significant digit
        Dlist *t1 = *tail1;

        // Temporary list to store current partial product
        Dlist *tempH = NULL;
        Dlist *tempT = NULL;

        // Add positional zeros for place value shifting
        for (int i = 0; i < pos; i++)
            insert_at_last(&tempH, &tempT, 0);

        // Multiply each digit of first number with current digit of second number
        while (t1)
        {
            // Multiply digits and add carry
            int mul = (t1->data * t2->data) + carry;

            // Update carry and current digit
            carry = mul / 10;
            mul = mul % 10;

            // Insert result digit at the beginning of temp list
            insert_at_first(&tempH, &tempT, mul);

            // Move to previous digit of first number
            t1 = t1->prev;   // VERY IMPORTANT
        }

        // Insert remaining carry if present
        if (carry)
            insert_at_first(&tempH, &tempT, carry);

        // Create new list to store addition result
        Dlist *newH = NULL;
        Dlist *newT = NULL;

        // Add current partial product to final result
        addition(&tempH, &tempT, headR, tailR, &newH, &newT);

        // Update final result pointers
        *headR = newH;
        *tailR = newT;

        // Move to next digit of second number
        t2 = t2->prev;   // VERY IMPORTANT

        // Increment position for next partial product
        pos++;
    }

    // Remove leading zeros from final result
    remove_leading_zeros(headR, tailR);

    // Return success after multiplication
    return SUCCESS; 
}
