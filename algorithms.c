/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/01 15:48:59 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_strategy	get_adaptive_strategy(t_data *data)
{
	if (data->disorder < 0.2)
		return (STRAT_SIMPLE);
	if (data->disorder < 0.5)
		return (STRAT_MEDIUM);
	return (STRAT_COMPLEX);
}

static void	sort_dispatch(t_data *data)
{
	if (data->a.size <= 3)
		sort_three(data);
	else if (data->a.size <= 5)
		sort_five(data);
	else if (data->actual_strategy == STRAT_SIMPLE)
		sort_simple(data);
	else if (data->actual_strategy == STRAT_MEDIUM)
		sort_medium(data);
	else
		sort_complex(data);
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
	if (data->a.size <= 5)
		data->actual_strategy = STRAT_SIMPLE;
	if (!stack_is_sorted(&data->a))
		sort_dispatch(data);
}
