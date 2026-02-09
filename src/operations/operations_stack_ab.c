/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_stack_ab.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 09:40:56 by yghergho          #+#    #+#             */
/*   Updated: 2026/02/05 11:51:14 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ss(t_stack **a, t_stack **b, int print, t_bench *bench)
{
	if (!a || !b)
		return ;
	sa(a, 0, bench);
	sb(b, 0, bench);
	if (print)
	{
		write(1, "ss\n", 3);
		bench->ss++;
	}
}

void	rr(t_stack **a, t_stack **b, int print, t_bench *bench)
{
	if (!a || !b)
		return ;
	ra(a, 0, bench);
	rb(b, 0, bench);
	if (print)
	{
		write(1, "rr\n", 3);
		bench->rr++;
	}
}

void	rrr(t_stack **a, t_stack **b, int print, t_bench *bench)
{
	if (!a || !b)
		return ;
	rra(a, 0, bench);
	rrb(b, 0, bench);
	if (print)
	{
		write(1, "rrr\n", 4);
		bench->rrr++;
	}
}
