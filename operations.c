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
	if(!*head)
	{
		Dlist *new = malloc(sizeof(Dlist));
		new->data = data;
		new->next = NULL;
		new->prev = NULL;
		*head = new;
		*tail = new;
	}
	else
	{
		Dlist *new = malloc(sizeof(Dlist));
		new->data = data;
		new->next = NULL;
		new->prev = *tail;
        (*tail)->next = new;
		*tail = new;
	}
}

void insertFirst(Dlist **head, Dlist **tail, int data)
{
	if(!*head)
	{
		Dlist *new = malloc(sizeof(Dlist));
		new->data = data;
		new->next = NULL;
		new->prev = NULL;
		*head = new;
		*tail = new;
	}
	else
	{
		Dlist *new = malloc(sizeof(Dlist));
		new->data = data;
		new->next = *head;
		new->prev = NULL;
        (*head)->prev = new;
		*head = new;
	}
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

int getOperand(Dlist **head, Dlist **tail, char op[])
{
	int i=0;
	while(op[i])
	{
		if(i==0)
		{
			if(!isdigit(op[i]))
				return FAILURE;
			Dlist *new = malloc(sizeof(Dlist));
			new->data = op[i]-'0';
			new->prev = NULL;
			new->next = NULL;
			*head = new;
			*tail = new;
		}
		else
		{
			if(!isdigit(op[i]))
				return FAILURE;
			Dlist *new = malloc(sizeof(Dlist));
			new->data = op[i]-'0';
			new->prev = *tail;
			new->next = NULL;
			(*tail)->next = new;
			*tail = new;
		}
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

	if(getOperand(head1, tail1, argv[1])==FAILURE)
		return FAILURE;
	if(getOperand(head2, tail2, argv[3])==FAILURE)
		return FAILURE;

	removeLeading0s(head1);
	removeLeading0s(head2);
	
	printf("Op1: ");
	print(*head1);
	printf("\nOp2: ");
	print(*head2);
	printf("\n");

    return SUCCESS;
}