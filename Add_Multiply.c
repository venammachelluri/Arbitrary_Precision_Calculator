#include "apc.h"
// addition
Status addition(Dlist *tail1, Dlist *tail2, Dlist **head3, Dlist **tail3)
{

    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    long long int res, carry = 0;
    while (temp1 != NULL || temp2 != NULL)
    {
        res = carry;

        if (temp1 != NULL)
            res += temp1->data;

        if (temp2 != NULL)
            res += temp2->data;

        carry = res / 10;
        res = res % 10;

        Insert_first(head3, tail3, res);

        if (temp1 != NULL)
            temp1 = temp1->prev;

        if (temp2 != NULL)
            temp2 = temp2->prev;
    }

    if (carry)
        Insert_first(head3, tail3, carry);

    return SUCCESS;
}

// multiplication
Status multiplication(Dlist *tail1, Dlist *tail2, Dlist **head3, Dlist **tail3)
{
    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    Dlist *r1head = NULL, *r1tail = NULL;
    Dlist *r2head = NULL, *r2tail = NULL;
    Dlist *r3head = NULL, *r3tail = NULL;

    int res, carry = 0;

    while (temp2 != NULL)
    {
        temp1 = tail1;
        carry = 0;

        // multiply and store in r2
        while (temp1 != NULL)
        {
            res = (temp1->data * temp2->data) + carry;

            carry = res / 10;
            res = res % 10;

            Insert_first(&r2head, &r2tail, res);

            temp1 = temp1->prev;
        }

        if (carry)
            Insert_first(&r2head, &r2tail, carry);

        if (r1head == NULL)
        {
            r1head = r2head;
            r1tail = r2tail;

            r2head = NULL;
            r2tail = NULL;
        }
        else
        {
            // shift r2 by one decimal position
            Insert_last(&r2head, &r2tail, 0);

            addition(r1tail, r2tail, &r3head, &r3tail);

            // update r1 with r3
            r1head = r3head;
            r1tail = r3tail;

            r2head = NULL;
            r2tail = NULL;

            r3head = NULL;
            r3tail = NULL;
        }

        temp2 = temp2->prev;
    }

    *head3 = r1head;
    *tail3 = r1tail;

    return SUCCESS;
}
