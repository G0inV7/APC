#include "apc.h"

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;
	int carry = 0;
	
	*headR = NULL;
	*tailR = NULL;

	while(temp1 || temp2 || carry)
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
		int data = op1 + op2 + carry;
		carry = data/10;
		data %= 10;

		insertFirst(headR, tailR, data);
	}

	removeLeading0s(headR);

	printf("Add Result: ");
	print(*headR);
	printf("\n");

	return SUCCESS;
}
