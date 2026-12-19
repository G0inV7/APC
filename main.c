#include "apc.h"

int sign1 = 0;
int sign2 = 0;
int sign = 0;

int main(int argc, char* argv[])
{
	/* Declare the pointers */
	if (argc != 4 || strlen(argv[2]) != 1)
	{
		printf("Invalid Input Format\n FORMAT: <OP1> <+,-,x,/> <OP2>\n");
		return 1;
	}
      
	Dlist *head1 = NULL, *tail1 = NULL;
	Dlist *head2 = NULL, *tail2 = NULL; 
	Dlist *headR = NULL, *tailR = NULL;
	Dlist *headRem = NULL, *tailRem = NULL;

	char operator = argv[2][0];


	switch (operator)
	{
		case '+':
			{
				if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
				{
					printf("Invalid Operands\n");
					return 1;
				}

				if (sign1 == sign2)
				{
					addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
					sign = sign1;
				}
				else if (list_compare(head1, tail1, head2, tail2))
				{
					subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
					sign = sign1;
				}
				else
				{
					subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
					sign = sign2;
				}

				if (isZero(headR))
					sign = 0;

				printf("Add Result: ");
				printResult(headR, sign);
				break;
			}
			/* call the function to perform the subtraction operation */
		case '-':	
			{
				if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
				{
					printf("Invalid Operands\n");
					return 1;
				}

				/* op1 - op2 is equivalent to op1 + (-op2) */
				int eff_sign2 = !sign2;

				if (sign1 == eff_sign2)
				{
					addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
					sign = sign1;
				}
				else if (list_compare(head1, tail1, head2, tail2))
				{
					subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
					sign = sign1;
				}
				else
				{
					subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
					sign = eff_sign2;
				}

				if (isZero(headR))
					sign = 0;

				printf("Sub Result: ");
				printResult(headR, sign);
				break;
			}
			/* call the function to perform the subtraction operation */
		case 'x':
			{
				if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
				{
					printf("Invalid Operands\n");
					return 1;
				}

				multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
				sign = isZero(headR) ? 0 : (sign1 ^ sign2);

				printf("Mul Result: ");
				printResult(headR, sign);
				break;
			}
			/* call the function to perform the subtraction operation */
		case '/':
			{
				if (digit_to_list(&head1, &tail1, &head2, &tail2, argv) == FAILURE)
				{
					printf("Invalid Operands\n");
					return 1;
				}

				if (division(&head1, &tail1, &head2, &tail2, &headR, &tailR, &headRem, &tailRem) == SUCCESS)
				{
					sign = isZero(headR) ? 0 : (sign1 ^ sign2);
					int rem_sign = isZero(headRem) ? 0 : sign1;

					printf("Div Result: ");
					printResult(headR, sign);

					printf("Rem Result: ");
					printResult(headRem, rem_sign);
				}
				break;
			}
			/* call the function to perform the subtraction operation */
		default:
			printf("Invalid Input:-( Try again...\n");
	}

	deleteList(&head1);
	deleteList(&head2);
	deleteList(&headR);
	deleteList(&headRem);

	return 0;
}
