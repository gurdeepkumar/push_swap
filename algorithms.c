/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/29 21:09:06 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_strategy	get_adaptive_strategy(t_data *data)
{
	if (data->a.size <= 5 || data->disorder < 0.2)
		return (STRAT_SIMPLE);
	if (data->disorder < 0.5)
		return (STRAT_MEDIUM);
	return (STRAT_COMPLEX);
}

static void	select_adaptive(t_data *data)
{
	data->actual_strategy = get_adaptive_strategy(data);
	if (data->actual_strategy == STRAT_SIMPLE)
		sort_adaptive_low(data);
	else if (data->actual_strategy == STRAT_MEDIUM)
		sort_medium(data);
	else
		sort_complex(data);
}

static void	sort_dispatch(t_data *data)
{
	if (data->strategy == STRAT_SIMPLE)
	{
		data->actual_strategy = STRAT_SIMPLE;
		sort_simple(data);
	}
	else if (data->strategy == STRAT_MEDIUM)
	{
		data->actual_strategy = STRAT_MEDIUM;
		sort_medium(data);
	}
	else if (data->strategy == STRAT_COMPLEX)
	{
		data->actual_strategy = STRAT_COMPLEX;
		sort_complex(data);
	}
	else
		select_adaptive(data);
}

static int	sort_small(t_data *data)
{
	if (data->a.size > 5)
		return (0);
	data->actual_strategy = STRAT_SIMPLE;
	if (data->a.size == 2)
		sa(data, 1);
	else if (data->a.size == 3)
		sort_three(data);
	else
		sort_five(data);
	return (1);
}

void	sort_stack(t_data *data)
{
	if (data->a.size <= 1)
	{
		if (data->strategy == STRAT_ADAPTIVE)
			data->actual_strategy = STRAT_SIMPLE;
		else
			data->actual_strategy = data->strategy;
		return ;
	}
	assign_indices(&data->a);
	data->disorder = compute_disorder(&data->a);
	if (data->strategy == STRAT_ADAPTIVE)
		data->actual_strategy = get_adaptive_strategy(data);
	else
		data->actual_strategy = data->strategy;
	if (stack_is_sorted(&data->a))
		return ;
	if (data->strategy != STRAT_ADAPTIVE)
		sort_dispatch(data);
	else if (!sort_small(data))
		select_adaptive(data);
}
