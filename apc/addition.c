#include "apc.h"
#include<stdio.h>

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	// Initialize pointers to the last nodes of both numbers
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;
	
	// Variable to store carry during addition
	int carry = 0;

	// Loop until both lists are completely processed
	while (temp1 != NULL || temp2 != NULL)
	{
		// Get digit from first list or 0 if list is exhausted
		int digit1 = (temp1 != NULL) ? temp1->data : 0;

		// Get digit from second list or 0 if list is exhausted
		int digit2 = (temp2 != NULL) ? temp2->data : 0;

		// Calculate sum of digits and carry
		int sum = digit1 + digit2 + carry;

		// Update carry and reduce sum to single digit if needed
		if (sum > 9)
		{
			carry = 1;
			sum = sum % 10;
		}
		else
		{
			carry = 0;
		}

		// Insert the result digit at the beginning of result list
		if (insert_at_first(headR, tailR, sum) == FAILURE)
		{
			return FAILURE;
		}

		// Move to previous node in first list
		if (temp1 != NULL)
		{
			temp1 = temp1->prev;
		}

		// Move to previous node in second list
		if (temp2 != NULL)
		{
			temp2 = temp2->prev;
		}
	}

	// Insert remaining carry if present
	if (carry)
	{
		insert_at_first(headR, tailR, carry);
	}

	// Remove any leading zeros from the result list
	remove_leading_zeros(headR, tailR);

	// Return success after successful addition
	return SUCCESS;
} 