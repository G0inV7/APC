#include "apc.h"

int sign = 0;

int main(int argc, char* argv[])
{
	/* Declare the pointers */
	if(argc != 4)
	{
		printf("Invalid Input Format\n FORMAT: <OP1> <+,-,x,/> <OP2>\n");
		return 1;
	}
      
	Dlist *head1 = NULL, *tail1 = NULL;
	Dlist *head2 = NULL, *tail2 = NULL; 
	Dlist *headR = NULL, *tailR = NULL;

	char operator=argv[2][0];


	switch (operator)
	{
		case '+':
			if(digit_to_list(&head1,&tail1,&head2,&tail2,argv)==FAILURE)
			{
				printf("Invalid Operands\n");
				return 1;
			}
			/* call the function to perform the addition operation */
			addition(&head1,&tail1,&head2,&tail2,&headR,&tailR);
			break;
		case '-':	
			if(digit_to_list(&head1,&tail1,&head2,&tail2,argv)==FAILURE)
			{
				printf("Invalid Operands\n");
				return 1;
			}
			if(list_compare(head1,tail1,head2,tail2)==0){
				sign = 1;
				printf("Swap\n");
				subtraction(&head2,&tail2,&head1,&tail1,&headR,&tailR);
			}
			else
				subtraction(&head1,&tail1,&head2,&tail2,&headR,&tailR);
			/* call the function to perform the subtraction operation */
			break;
		case 'x':
			if(digit_to_list(&head1,&tail1,&head2,&tail2,argv)==FAILURE)
			{
				printf("Invalid Operands\n");
				return 1;
			}	
			/* call the function to perform the multiplication operation */
			multiplication(&head1,&tail1,&head2,&tail2,&headR,&tailR);
			break;
		case '/':
			if(digit_to_list(&head1,&tail1,&head2,&tail2,argv)==FAILURE)
			{
				printf("Invalid Operands\n");
				return 1;
			}
			/* call the function to perform the division operation */
			division(&head1,&tail1,&head2,&tail2,&headR,&tailR);
			break;
		default:
			printf("Invalid Input:-( Try again...\n");
	}

	return 0;
}
