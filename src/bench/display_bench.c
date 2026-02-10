/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_bench.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 12:33:31 by yghergho          #+#    #+#             */
/*   Updated: 2026/02/10 13:43:58 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static	void	ft_put_percentage(double val, int fd)
{
	int	integer_part;
	int	decimal_part;

	integer_part = (int)val;
	decimal_part = (int)((val - integer_part) * 100);
	ft_putnbr_fd(integer_part, fd);
	ft_putstr_fd(".", fd);
	if (decimal_part < 10)
		ft_putnbr_fd(0, fd);
	ft_putnbr_fd(decimal_part, fd);
	ft_putstr_fd("%", fd);
}

static	char	*mode_adaptive(char mode_u, double disorder, int lst_size)
{
	char	mode;
	int		level;

	mode = ft_tolower(mode_u);
	if (mode == 's')
		return ("Simple / (O(n^2))");
	if (mode == 'm')
		return ("Medium / (O(n√n))");
	if (mode == 'c')
		return ("Complex / (O(n log n))");
	if (mode == 'a')
	{
		level = select_ad(disorder, lst_size);
		if (level == 1)
			return ("Adaptive / (O(n^2))");
		if (level == 2)
			return ("Adaptive / (O(n√n))");
		if (level == 3)
			return ("Adaptive / (O(n log n))");
	}
	return ("Error");
}

static	int	get_total_op(t_bench *bench)
{
	int	total;

	if (!bench)
		return (0);
	total = bench->sa + bench->sb + bench->ss
		+ bench->pa + bench->pb
		+ bench->ra + bench->rb + bench->rr
		+ bench->rra + bench->rrb + bench->rrr;
	return (total);
}

void	display_operations(t_bench *bench)
{
	ft_putstr_fd("[bench] sa: ", 2);
	ft_putnbr_fd(bench->sa, 2);
	ft_putstr_fd(" sb: ", 2);
	ft_putnbr_fd(bench->sb, 2);
	ft_putstr_fd(" ss: ", 2);
	ft_putnbr_fd(bench->ss, 2);
	ft_putstr_fd(" pa: ", 2);
	ft_putnbr_fd(bench->pa, 2);
	ft_putstr_fd(" pb: ", 2);
	ft_putnbr_fd(bench->pb, 2);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd("[bench] ra: ", 2);
	ft_putnbr_fd(bench->ra, 2);
	ft_putstr_fd(" rb: ", 2);
	ft_putnbr_fd(bench->rb, 2);
	ft_putstr_fd(" rr: ", 2);
	ft_putnbr_fd(bench->rr, 2);
	ft_putstr_fd(" rra: ", 2);
	ft_putnbr_fd(bench->rra, 2);
	ft_putstr_fd(" rrb: ", 2);
	ft_putnbr_fd(bench->rrb, 2);
	ft_putstr_fd(" rrr: ", 2);
	ft_putnbr_fd(bench->rrr, 2);
	ft_putstr_fd("\n", 2);
}

void	display_bench(t_bench *bench, double disorder, int lst_size, char mode)
{
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_put_percentage(disorder * 100, 2);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(mode_adaptive(mode, disorder, lst_size), 2);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(get_total_op(bench), 2);
	ft_putstr_fd("\n", 2);
	display_operations(bench);
}
