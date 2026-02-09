/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 19:50:11 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/02/05 15:16:05 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"

static int	is_in_stack(t_stack *stack_a, int nb)
{
	while (stack_a)
	{
		if (nb == stack_a->nb)
			return (1);
		stack_a = stack_a->next;
	}
	return (0);
}

static int	parse_args(char **args, t_stack **stack_a)
{
	int			i;
	long int	nb;
	t_stack		*new;

	i = 0;
	while (args[i])
	{
		nb = ft_atol(args[i]);
		if (has_syntax_error(args[i]) || is_in_stack(*stack_a, nb))
			return (1);
		new = malloc(sizeof(t_stack));
		if (!new)
			return (1);
		new->nb = nb;
		new->next = NULL;
		ft_lstadd_back(stack_a, new);
		i++;
	}
	return (0);
}

static void	end_program(t_stack *stack_a, t_stack *stack_b, int error, char *op)
{
	free_stack(&stack_a);
	free_stack(&stack_b);
	if (error)
	{
		write(2, "Error\n", 6);
		free(op);
		exit(1);
	}
}

static void	do_op(t_stack **stack_a, t_stack **stack_b, char *op)
{
	if (!ft_strncmp(op, "sa\n", 4))
		sa(stack_a, 0, NULL);
	else if (!ft_strncmp(op, "sb\n", 4))
		sb(stack_b, 0, NULL);
	else if (!ft_strncmp(op, "ss\n", 4))
		ss(stack_a, stack_b, 0, NULL);
	else if (!ft_strncmp(op, "pa\n", 4))
		pa(stack_a, stack_b, 0, NULL);
	else if (!ft_strncmp(op, "pb\n", 4))
		pb(stack_a, stack_b, 0, NULL);
	else if (!ft_strncmp(op, "ra\n", 4))
		ra(stack_a, 0, NULL);
	else if (!ft_strncmp(op, "rb\n", 4))
		rb(stack_b, 0, NULL);
	else if (!ft_strncmp(op, "rr\n", 4))
		rr(stack_a, stack_b, 0, NULL);
	else if (!ft_strncmp(op, "rra\n", 5))
		rra(stack_a, 0, NULL);
	else if (!ft_strncmp(op, "rrb\n", 5))
		rrb(stack_b, 0, NULL);
	else if (!ft_strncmp(op, "rrr\n", 5))
		rrr(stack_a, stack_b, 0, NULL);
	else
		end_program(*stack_a, *stack_b, 1, op);
}

int	main(int ac, char **av)
{
	char	*op;
	t_stack	*stack_a;
	t_stack	*stack_b;

	if (ac == 1)
		return (0);
	stack_a = NULL;
	stack_b = NULL;
	if (parse_args(&av[1], &stack_a))
		end_program(stack_a, stack_b, 1, NULL);
	op = get_next_line(0);
	while (op)
	{
		do_op(&stack_a, &stack_b, op);
		free(op);
		op = get_next_line(0);
	}
	if (is_sorted(&stack_a) && ft_lstsize(stack_b) == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	end_program(stack_a, stack_b, 0, NULL);
}
