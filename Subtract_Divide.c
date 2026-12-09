#include "apc.h"
//subtraction
int compare_list(Dlist *head1, Dlist *head2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    int count1 = 0, count2 = 0;

    // counting nodes in both lists
    while (temp1)
    {
        count1++;
        temp1 = temp1->next;
    }

    while (temp2)
    {
        count2++;
        temp2 = temp2->next;
    }

    // comparing number of digits
    if (count1 > count2)
        return 1;

    if (count1 < count2)
        return -1;

    // comparing digits when lengths are equal
    temp1 = head1;
    temp2 = head2;

    while (temp1 && temp2)
    {
        if (temp1->data > temp2->data)
            return 1;

        if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}

Status subtraction(Dlist *tail1, Dlist *tail2, Dlist **head3, Dlist **tail3)
{
    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    int res, borrow = 0;

    while (temp1 != NULL || temp2 != NULL)
    {
        res = 0;

        if (temp1 != NULL)
        {
            res = temp1->data - borrow;
        }

        if (temp2 != NULL)
        {
            res = res - temp2->data;
        }

        borrow = 0;

        if (res < 0)
        {
            res = res + 10;
            borrow = 1;
        }

        Insert_first(head3, tail3, res);

        if (temp1 != NULL)
            temp1 = temp1->prev;

        if (temp2 != NULL)
            temp2 = temp2->prev;
    }

    // removing preceding zeros
    while (*head3 != *tail3 && (*head3)->data == 0)
    {
        Dlist *temp = *head3;
        *head3 = (*head3)->next;
        (*head3)->prev = NULL;
        free(temp);
    }

    return SUCCESS;
}

// division

Status division(Dlist *head1, Dlist *head2, Dlist **head3, Dlist **tail3)
{
    Dlist *temp1 = head1;
    Dlist *rem_head = NULL, *rem_tail = NULL;
    Dlist *sub_head = NULL, *sub_tail = NULL;

    // finding divisor tail
    Dlist *div_tail = head2;
    while (div_tail->next != NULL)
        div_tail = div_tail->next;

    // checking whether divisor is zero
    Dlist *temp = head2;
    int count = 0;

    while (temp != NULL)
    {
        if (temp->data != 0)
            count++;

        temp = temp->next;
    }

    if (count == 0)
        return FAILURE;

    // processing dividend digit by digit
    while (temp1 != NULL)
    {
        // bringing down the next dividend digit
        Insert_last(&rem_head, &rem_tail, temp1->data);

        // removing leading zeros from remainder
        while (rem_head != rem_tail && rem_head->data == 0)
        {
            Dlist *del = rem_head;
            rem_head = rem_head->next;
            rem_head->prev = NULL;
            free(del);
        }

        int qdigit = 0;

        // subtracting divisor until remainder becomes smaller
        while (compare_list(rem_head, head2) >= 0)
        {
            sub_head = NULL;
            sub_tail = NULL;

            // performing subtraction
            subtraction(rem_tail, div_tail, &sub_head, &sub_tail);

            // freeing old remainder
            while (rem_head != NULL)
            {
                Dlist *del = rem_head;
                rem_head = rem_head->next;
                free(del);
            }

            // updating remainder
            rem_head = sub_head;
            rem_tail = sub_tail;

            sub_head = NULL;
            sub_tail = NULL;

            qdigit++;
        }

        // inserting quotient digit
        Insert_last(head3, tail3, qdigit);

        temp1 = temp1->next;
    }

    // removing leading zeros from quotient
    while (*head3 != *tail3 && (*head3)->data == 0)
    {
        Dlist *del = *head3;
        *head3 = (*head3)->next;
        (*head3)->prev = NULL;
        free(del);
    }

    // freeing remainder
    while (rem_head != NULL)
    {
        Dlist *del = rem_head;
        rem_head = rem_head->next;
        free(del);
    }

    return SUCCESS;
}