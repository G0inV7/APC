#include "apc.h"

int division(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	if((*head2)->next == NULL && (*head2)->data == 0)
	{
		printf("Error: division by zero\n");
		return FAILURE;
	}
	Dlist *temp = *head1;
	
	Dlist *head3 = NULL, *tail3 = NULL, *headRem = NULL, *tailRem = NULL;
	while(temp)
	{
		int cnt = 0;
		insertLast(&head3, &tail3, temp->data);
		removeLeading0s(&head3);
		while(list_compare(head3, tail3, *head2, *tail2))
		{
			subtraction(&head3, &tail3, head2, tail2, &headRem, &tailRem);
			cnt++;
			deleteList(&head3);
			head3 = headRem;
			tail3 = tailRem;
			headRem = tailRem = NULL;
		}
		// printf("cnt: %d\n",cnt);
		insertLast(headR, tailR, cnt);
		temp = temp->next;
	}

	removeLeading0s(headR);

	printf("Div Result: ");
	print(*headR);
	printf("\n");

	printf("Rem Result: ");
	print(head3);
	printf("\n");
	
	return SUCCESS;
}
