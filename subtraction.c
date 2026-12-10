#include "apc.h"

extern int sign;
int subtraction(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	/* Definition goes here */
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;
	int borrow = 0;
	
	*headR = NULL;
	*tailR = NULL;

	while(temp1 || temp2)
	{
		int op1 = 0, op2 = 0;
		if(temp1){
			op1 = temp1->data;
			temp1 = temp1->prev;
		}
		if(temp2){
			op2 = temp2->data;
			temp2 = temp2->prev;
		}
		if(borrow)
		{
			op1 -= 1;
		}
		if(op1<op2)
		{
			op1 += 10;
			borrow = 1;
		}
		else
			borrow = 0;
		
		int data = op1 - op2;

		insertFirst(headR, tailR, data);
	}

	removeLeading0s(headR);

	if(sign)
	{
		(*headR)->data *= -1;
	}
	printf("Sub Result: ");
	print(*headR);
	printf("\n");

	return SUCCESS;
}
