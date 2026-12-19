#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
	struct node *prev;
	int data;
	struct node *next;
}Dlist;

extern int sign1;
extern int sign2;
extern int sign;

/* Include the prototypes here */
void print(Dlist *head);
int removeLeading0s(Dlist **head);
void insertLast(Dlist **head, Dlist **tail, int data);
void insertFirst(Dlist **head, Dlist **tail, int data);
void deleteList(Dlist **head);
int list_compare(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2);
void printResult(Dlist *head, int res_sign);
int isZero(Dlist *head);

/*store the operands into the list */
int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[]);

/*Addition */
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*subtraction*/
int subtraction(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*Multiplication*/
int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);


/*Division */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, Dlist **headRem, Dlist **tailRem);

#endif
