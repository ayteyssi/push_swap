/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_stack_b.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 09:40:56 by yghergho          #+#    #+#             */
/*   Updated: 2026/02/05 11:51:47 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sb(t_stack **b, int print, t_bench *bench)
{
	t_stack	*first;
	t_stack	*second;

	if (!b || !*b || !(*b)->next)
		return ;
	first = *b;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*b = second;
	if (print)
	{
		write(1, "sb\n", 3);
		bench->sb++;
	}
}

void	pb(t_stack **a, t_stack **b, int print, t_bench *bench)
{
	t_stack	*first_a;

	if (!a || !b || !*a)
		return ;
	first_a = *a;
	*a = first_a->next;
	first_a->next = *b;
	*b = first_a;
	if (print)
	{
		write(1, "pb\n", 3);
		bench->pb++;
	}
}

void	rb(t_stack **b, int print, t_bench *bench)
{
	t_stack	*first;
	t_stack	*current;

	if (!b || !*b || !(*b)->next)
		return ;
	first = *b;
	current = *b;
	*b = first->next;
	while (current->next)
		current = current->next;
	current->next = first;
	first->next = NULL;
	if (print)
	{
		write(1, "rb\n", 3);
		bench->rb++;
	}
}

void	rrb(t_stack **b, int print, t_bench *bench)
{
	t_stack	*last;
	t_stack	*current;

	if (!b || !*b || !(*b)->next)
		return ;
	current = *b;
	while (current->next->next)
		current = current->next;
	last = current->next;
	current->next = NULL;
	last->next = *b;
	*b = last;
	if (print)
	{
		write(1, "rrb\n", 4);
		bench->rrb++;
	}
}
