#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, Dlist **headRem, Dlist **tailRem)
{
	/* Definition goes here */
	if (isZero(*head2))
	{
		printf("Error: division by zero\n");
		return FAILURE;
	}
	
	Dlist *temp = *head1;
	
	Dlist *head3 = NULL, *tail3 = NULL, *subHead = NULL, *subTail = NULL;

	while (temp)
	{
		int cnt = 0;
		insertLast(&head3, &tail3, temp->data);
		removeLeading0s(&head3);

		while (list_compare(head3, tail3, *head2, *tail2))
		{
			subtraction(&head3, &tail3, head2, tail2, &subHead, &subTail);
			cnt++;
			deleteList(&head3);
			head3 = subHead;
			tail3 = subTail;
			subHead = subTail = NULL;
		}

		insertLast(headR, tailR, cnt);
		temp = temp->next;
	}

	removeLeading0s(headR);
	removeLeading0s(&head3);

	*headRem = head3;
	*tailRem = tail3;

	return SUCCESS;
}
