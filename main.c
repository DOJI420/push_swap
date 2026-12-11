#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include "libft.h"
#include "push_swap.h"

void	print_stack(stack *a, stack *b)
{
	t_node	*temp_a;
	t_node	*temp_b;

	temp_a = a->top;
	temp_b = b->top;
	printf("\n------------------------------------------------------------\n");
	while 	(temp_b != NULL || temp_a != NULL)
	{
		if (temp_a != NULL)
		{
			printf("%-8d", temp_a->value);
			temp_a = temp_a->next;
		}
		else
    		printf("%-8s", "");
		if (temp_b != NULL)
		{
			printf("%-8d", temp_b->value);
			temp_b = temp_b->next;
		}
		printf("\n");
	}
	printf("_       _\na       b");
}

int main(int argc, char **argv)
{
    // 1. Declare and initialize the stack as empty
    stack	a = {NULL};
	stack	b = {NULL};

	if (parsing_args(argc, argv, &a))
		return (1);
	print_stack(&a, &b);
	push(&a, &b);
	print_stack(&a, &b);
    float disA = disorder(&a);
	printf("\nA disorder: [%.2f]\n", disA);
    return (0);
}
