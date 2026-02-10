/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 08:15:27 by yghergho          #+#    #+#             */
/*   Updated: 2026/02/10 13:43:24 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "libft.h"

typedef struct s_tab
{
	int	nb;
	int	index;
}	t_tab;

typedef struct s_config
{
	int		is_mode;
	int		is_bench;
	char	mode;
}	t_config;

typedef struct s_bench
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
	int	print;
}	t_bench;

// Operations function
void	sa(t_stack **a, int print, t_bench *bench);
void	sb(t_stack **b, int print, t_bench *bench);
void	ss(t_stack **a, t_stack **b, int print, t_bench *bench);
void	pa(t_stack **a, t_stack **b, int print, t_bench *bench);
void	pb(t_stack **a, t_stack **b, int print, t_bench *bench);
void	ra(t_stack **a, int print, t_bench *bench);
void	rb(t_stack **b, int print, t_bench *bench);
void	rr(t_stack **a, t_stack **b, int print, t_bench *bench);
void	rra(t_stack **a, int print, t_bench *bench);
void	rrb(t_stack **b, int print, t_bench *bench);
void	rrr(t_stack **a, t_stack **b, int print, t_bench *bench);

// Sort algo functions
void	simple_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void	complex_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench);
void	medium_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench);

// optimized rotations functions
void	rotate_b(t_stack **stack_b, int to_find1, int to_find2, t_bench *bench);
void	rotate_a(t_stack **stack_a, int min, int size_bucket, t_bench *bench);

// Select right algo functions
int		select_ad(double disorder, int lst_size);
int		is_sorted(t_stack **stack_a);
void	select_sort(t_stack **stack_a, t_config *config);

// Parsing functions
int		parse_flags(char *str, t_config *config);
int		process_args(int ac, char **av, t_stack **stack);
int		has_syntax_error(char *str);

// Bench functions
void	display_bench(t_bench *bench, double disorder, int lst_size, char mode);

// Utils
void	free_stack(t_stack **stack);

#endif
