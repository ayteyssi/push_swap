/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_flags.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 07:47:50 by yghergho          #+#    #+#             */
/*   Updated: 2026/01/28 14:19:54 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	is_valid_flag(char *str)
{
	if (ft_strncmp(str, "--simple", 7) == 0)
		return ('s');
	if (ft_strncmp(str, "--medium", 9) == 0)
		return ('m');
	if (ft_strncmp(str, "--complex", 10) == 0)
		return ('c');
	if (ft_strncmp(str, "--adaptive", 13) == 0)
		return ('a');
	return (0);
}

int	parse_flags(char *str, t_config *config)
{
	char	mode;

	if (ft_strncmp(str, "--bench", 8) == 0)
	{
		if (config->is_bench == 1)
			return (1);
		config->is_bench = 1;
		return (0);
	}
	mode = is_valid_flag(str);
	if (mode != 0)
	{
		if (config->is_mode == 1)
			return (1);
		config->mode = mode;
		config->is_mode = 1;
		return (0);
	}
	return (1);
}
