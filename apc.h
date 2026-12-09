#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Node
{
    int data;
    struct Node *prev ;
    struct Node *next ;
} Dlist;

typedef struct expression
{
    char *operand1;
    char *operand2;
    char ch;
    int sign1;
    int sign2;
    long long int result;

} Exp;

#define SUCCESS 0
#define FAILURE -1
#define Status int

#define ORANGE "\033[38;5;208m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"

Status validate (int argc , char* argv[],Exp *expr);
Status check_is_digits(char *op);
Status validate_operator(char *op);
Status Insert_first(Dlist **head, Dlist **tail, int data);
Status Insert_last(Dlist **head, Dlist **tail, int data);
Status addition(Dlist *tail1, Dlist *tail2, Dlist **head3, Dlist **tail3);
int compare_list(Dlist *head1, Dlist *head2);
Status subtraction(Dlist *tail1, Dlist *tail2, Dlist **head3, Dlist **tail3);
void print_list(Dlist *head, Exp *expr);
Status multiplication(Dlist *tail1, Dlist *tail2, Dlist **head3, Dlist **tail3);
Status division(Dlist *head1, Dlist *head2, Dlist **head3, Dlist **tail3);
void print_result(Dlist *head);



#endif

