#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct s_node {
    int value;
    struct s_node *next;
} t_node;

typedef struct {
    t_node *top;
} Stack;

float	calc_disorder(stack *a, int size)
{
	int		mistakes = 0;
	int		pairs = 0;
	t_node	*curr = a->top;
	t_node	*runner = a->top;

	while (curr != NULL)
	{
		curr = curr->next;
		while(j < size)
			runner = runner->next;
			pairs++:
			if (curr->value > runner->value)
				mistake++;
	}
	return (double)mistakes / pairs;
}

void	free_stack(stack *s)
{
	t_node *temp;
	
	temp = s->top;
	s->top = s->top->next;
	free(temp);
}

int	main()
{
	t_node	*a;


}