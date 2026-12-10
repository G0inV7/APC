#include "apc.h"

int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	int cnt = 0;
	Dlist *temp1 = *tail1, *temp2 = *tail2, *headR1 = NULL, *tailR1 = NULL, *headR2 = NULL, *tailR2 = NULL;

	while(temp2)
	{
		temp1 = *tail1;
		int carry = 0;
		for(int i=0; i<cnt; i++)
		{
			insertFirst(&headR1, &tailR1, 0);
		} 
		
		while(temp1 || carry)
		{
			int op = 0;
			if(temp1) {
				op = temp1->data;
				temp1 = temp1->prev;
			}
			int res = temp2->data * op;
			// printf("%d %d\n",res,carry);
			res += carry;
			carry = res/10;
			res %= 10;
			// printf("%d %d\n",res,carry);
			insertFirst(&headR1, &tailR1, res);
		}
		
		// printf("headR1: ");
		// print(headR1);
		// printf("\n");

		addition(&headR1, &tailR1, &headR2, &tailR2, headR, tailR);
		// printf("\033[F");
		deleteList(&headR2);
		headR2 = *headR;
		tailR2 = *tailR;
		*headR = *tailR = NULL;

		
		// printf("headR2: ");
		// print(headR2);
		// printf("\n");

		deleteList(&headR1);
		tailR1 = NULL;

		temp2 = temp2->prev;
		cnt++;
	}

	*headR = headR2;
	*tailR = tailR2;

	removeLeading0s(headR);

	printf("Mul Result: ");
	print(*headR);
	printf("\n");

	return SUCCESS;
}
