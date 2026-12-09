#include "apc.h"

Status Insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *node = malloc(sizeof(Dlist));

    if (node == NULL)
        return FAILURE;

    node->data = data;
    node->prev = *tail;
    node->next = NULL;

    // checking whether the list is empty.
    if (*head == NULL)
    {

        *head = node;
        *tail = node;
        return SUCCESS;
    }

    // connecting the new node after the current last node.
    (*tail)->next = node;

    // updating tail to point to the new last node.
    *tail = node;

    return SUCCESS;
}
Status Insert_first(Dlist **head, Dlist **tail, int data)
{
    // create a newnode by dynamic memory allocation
    Dlist *node = malloc(sizeof(Dlist));

    // check whether create of node successfull or not
    if (node == NULL)
    {
        return FAILURE;
    }

    // assign new node ==> data,prev and next
    node->data = data;
    node->prev = NULL;
    node->next = *head;

    // if list empty
    if (*head == NULL)
    {
        *head = node;
        *tail = node;
        return SUCCESS;
    }

    // if list not empty
    (*head)->prev = node;
    *head = node;

    return SUCCESS;
}

void print_list(Dlist *head3, Exp *expr)
{
    int result = 0;
    /* Cheking the list is empty or not */
    if (head3 == NULL)
    {
        printf("INFO : List is empty\n");
    }
    else
    {
        printf(MAGENTA "Head " RESET);
        printf("->");
        while (head3)
        {
            /* Printing the list */
            printf(CYAN "%d " RESET, head3->data);
            printf("<-");
            result = result * 10 + (head3->data);

            /* Travering in forward direction */
            head3 = head3->next;
            if (head3)
                printf("> ");
        }
        printf(MAGENTA " Tail\n" RESET);
    }
    expr->result = result;
}
