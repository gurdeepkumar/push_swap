/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/02 13:34:51 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	check_flag(const char *arg, t_data *data, int *strat_set)
{
	if (ft_strcmp(arg, "--simple") == 0 && *strat_set < 1)
	{
		data->strategy = STRAT_SIMPLE;
		(*strat_set)++;
	}
	else if (ft_strcmp(arg, "--medium") == 0 && *strat_set < 1)
	{
		data->strategy = STRAT_MEDIUM;
		(*strat_set)++;
	}
	else if (ft_strcmp(arg, "--complex") == 0 && *strat_set < 1)
	{
		data->strategy = STRAT_COMPLEX;
		(*strat_set)++;
	}
	else if (ft_strcmp(arg, "--adaptive") == 0 && *strat_set < 1)
	{
		data->strategy = STRAT_ADAPTIVE;
		(*strat_set)++;
	}
	else if (ft_strcmp(arg, "--bench") == 0)
		data->bench.enabled = 1;
	else
		return (0);
	return (1);
}

int	parse_arguments(int argc, char **argv, t_data *data)
{
	int	i;
	int	strat_set;

	i = 1;
	strat_set = 0;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			if (!check_flag(argv[i], data, &strat_set))
				return (0);
		}
		else
		{
			if (!parse_string(argv[i], data))
				return (0);
		}
		i++;
	}
	if (has_duplicates(&data->a))
		return (0);
	return (1);
}
