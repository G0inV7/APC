#include "apc.h"

void deleteList(Dlist **head)
{
    while(*head)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

void insertLast(Dlist **head, Dlist **tail, int data)
{
	Dlist *new = malloc(sizeof(Dlist));
	if (!new)
		return;
	new->data = data;
	new->next = NULL;
	new->prev = *tail;

	if (!*head)
		*head = new;
	else
		(*tail)->next = new;

	*tail = new;
}

void insertFirst(Dlist **head, Dlist **tail, int data)
{
	Dlist *new = malloc(sizeof(Dlist));
	if (!new)
		return;
	new->data = data;
	new->next = *head;
	new->prev = NULL;

	if (!*head)
		*tail = new;
	else
		(*head)->prev = new;

	*head = new;
}

int removeLeading0s(Dlist **head)
{
	if(!*head)
		return FAILURE;
	while((*head)->next && (*head)->data==0)
	{
		*head = (*head)->next;
		free((*head)->prev);
		(*head)->prev = NULL;
	}

	return SUCCESS;
}

int list_compare(Dlist *head1,Dlist *tail1,Dlist *head2,Dlist *tail2)
{
	int cnt1 = 0, cnt2 = 0;
	Dlist *temp1 = head1, *temp2 = head2;
	while(head1 || head2)
	{
		if(head1!=NULL){
			cnt1++;
			head1 = head1->next;
		}
		if(head2!=NULL){
			cnt2++;
			head2 = head2->next;
		}
	}
	// printf("cnt 1: %d, 2: %d\n",cnt1,cnt2);
	if(cnt1>cnt2)
		return 1;
	else if(cnt1<cnt2)
		return 0;
	else
	{
		while(temp1 || temp2)
		{
			if(temp1->data<temp2->data)
				return 0;
			else if(temp1->data>temp2->data)
				return 1;
			else
			{
				temp1 = temp1->next;
				temp2 = temp2->next;
			}
		}

	}
	return 1;
}

int getOperand(Dlist **head, Dlist **tail, char op[], int *sign)
{
	int i=0;
	*sign = 0;
	if(op[i]=='-')
	{
		*sign = 1;
		i++;
	}
	else if(op[i]=='+')
		i++;

	if (op[i] == '\0')
		return FAILURE;

	
	while (op[i])
	{
		if (!isdigit((unsigned char)op[i]))
		{
			deleteList(head);
			*tail = NULL;
			return FAILURE;
		}
		insertLast(head, tail, op[i] - '0');
		i++;
	}

	return SUCCESS;
}

void print(Dlist *head)
{
	if(head == NULL)
		return;

	
	while(head!=NULL)
	{
		printf("%d",head->data);
		head = head->next;
	}
}

int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[])
{

	if(getOperand(head1, tail1, argv[1], &sign1)==FAILURE)
		return FAILURE;
	if(getOperand(head2, tail2, argv[3], &sign2)==FAILURE)
		return FAILURE;

	removeLeading0s(head1);
	removeLeading0s(head2);
	
	if (isZero(*head1))
		sign1 = 0;
	if (isZero(*head2))
		sign2 = 0;

	printf("Op1: ");
	printResult(*head1, sign1);
	printf("Op2: ");
	printResult(*head2, sign2);
	printf("\n");

    return SUCCESS;
}

int isZero(Dlist *head)
{
	return (head != NULL && head->next == NULL && head->data == 0);
}

void printResult(Dlist *head, int res_sign)
{
	if (res_sign && !isZero(head))
		printf("-");
	print(head);
	printf("\n");
}