/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_stack_a.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 09:40:56 by yghergho          #+#    #+#             */
/*   Updated: 2026/02/05 11:50:53 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_stack **a, int print, t_bench *bench)
{
	t_stack	*first;
	t_stack	*second;

	if (!a || !*a || !(*a)->next)
		return ;
	first = *a;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*a = second;
	if (print)
	{
		write(1, "sa\n", 3);
		bench->sa++;
	}
}

void	pa(t_stack **a, t_stack **b, int print, t_bench *bench)
{
	t_stack	*first_b;

	if (!a || !b || !*b)
		return ;
	first_b = *b;
	*b = first_b->next;
	first_b->next = *a;
	*a = first_b;
	if (print)
	{
		write(1, "pa\n", 3);
		bench->pa++;
	}
}

void	ra(t_stack **a, int print, t_bench *bench)
{
	t_stack	*first;
	t_stack	*current;

	if (!a || !*a || !(*a)->next)
		return ;
	first = *a;
	current = *a;
	*a = first->next;
	while (current->next)
		current = current->next;
	current->next = first;
	first->next = NULL;
	if (print)
	{
		write(1, "ra\n", 3);
		bench->ra++;
	}
}

void	rra(t_stack **a, int print, t_bench *bench)
{
	t_stack	*last;
	t_stack	*current;

	if (!a || !*a || !(*a)->next)
		return ;
	current = *a;
	while (current->next->next)
		current = current->next;
	last = current->next;
	current->next = NULL;
	last->next = *a;
	*a = last;
	if (print)
	{
		write(1, "rra\n", 4);
		bench->rra++;
	}
}
