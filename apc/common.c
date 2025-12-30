#include "apc.h"
#include<stdio.h>
#include<stdlib.h>

/* Insert a node at the end of the doubly linked list */
int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    // Allocate memory for new node
    Dlist *new = malloc(sizeof(Dlist));

    // Check for memory allocation failure
    if (new == NULL)
    {
        printf("Failed in memory allocation at insert_at_last\n");
        return FAILURE;
    }

    // Initialize new node data and pointers
    new->data = data;
    new->next = NULL;
    new->prev = NULL;

    // If list is empty, set head and tail to new node
    if (*head == NULL && *tail == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    // Link new node at the end of the list
    new->prev = *tail;
    (*tail)->next = new;
    *tail = new;

    return SUCCESS;
}

/* Insert a node at the beginning of the doubly linked list */
int insert_at_first(Dlist **head, Dlist **tail, int data)
{
    // Allocate memory for new node
    Dlist *new = malloc(sizeof(Dlist));

    // Check for memory allocation failure
    if (new == NULL)
    {
        printf("Failed in memory allocation at insert_at_first\n");
        return FAILURE;
    }

    // Initialize new node data and pointers
    new->data = data;
    new->next = NULL;
    new->prev = NULL;

    // If list is empty, set head and tail to new node
    if (*head == NULL && *tail == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    // Insert new node before current head
    new->next = *head;
    (*head)->prev = new;
    *head = new;

    return SUCCESS;
}

/* Convert command line digit strings into linked lists */
int digit_to_list(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, char *argv[])
{
    // Get operand strings from command line arguments
    char *operand1 = argv[1];
    char *operand2 = argv[3];

    int i = 0;

    // Convert first operand into linked list
    while (operand1[i])
    {
        // Validate numeric character
        if (!(operand1[i] >= '0' && operand1[i] <= '9'))
        {
            printf("Only Numbers are allowed check operand 1\n");
            return FAILURE;
        }

        // Insert digit into first list
        if (insert_at_last(head1, tail1, operand1[i] - '0') == FAILURE)
        {
            return FAILURE;
        }
        i++;
    }

    i = 0;

    // Convert second operand into linked list
    while (operand2[i])
    {
        // Validate numeric character
        if (!(operand2[i] >= '0' && operand2[i] <= '9'))
        {
            printf("Only Numbers are allowed check operand 2\n");
            return FAILURE;
        }

        // Insert digit into second list
        if (insert_at_last(head2, tail2, operand2[i] - '0') == FAILURE)
        {
            return FAILURE;
        }
        i++;
    }

    return SUCCESS;
}

/* Print all elements of the doubly linked list */
void printlist(Dlist *head)
{
    // Traverse and print each digit
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

/* Compare two numbers represented as linked lists */
int list_compare(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;
    int count1 = 0, count2 = 0;

    // Count digits of first number
    while (temp1)
    {
        count1++;
        temp1 = temp1->next;
    }

    // Count digits of second number
    while (temp2)
    {
        count2++;
        temp2 = temp2->next;
    }

    // Compare based on number of digits
    if (count1 < count2)
        return -1;
    if (count1 > count2)
        return 1;

    // Compare digit by digit if lengths are equal
    while (head1 && head2)
    {
        if (head1->data > head2->data)
            return 1;
        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    // Return 0 if both numbers are equal
    return 0;
}

/* Remove leading zeros from the result list */
void remove_leading_zeros(Dlist **headR, Dlist **tailR)
{
    // If list is empty, nothing to remove
    if (*headR == NULL)
    {
        return;
    }

    // Remove zeros until a non-zero digit or last node is reached
    while (((*headR)->data == 0) && (*headR)->next != NULL)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }
}
