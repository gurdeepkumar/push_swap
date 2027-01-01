/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms_simple.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/01 15:48:54 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	bring_to_top_a(t_data *data, int target_idx)
{
	int	pos;

	pos = get_node_pos(&data->a, target_idx);
	if (pos <= data->a.size / 2)
	{
		while (data->a.top->index != target_idx)
			ra(data, 1);
	}
	else
	{
		while (data->a.top->index != target_idx)
			rra(data, 1);
	}
}

void	sort_simple(t_data *data)
{
	int	min_idx;

	if (data->a.size == 2)
	{
		if (!stack_is_sorted(&data->a))
			sa(data, 1);
		return ;
	}
	while (data->a.size > 3)
	{
		min_idx = get_min_index(&data->a);
		bring_to_top_a(data, min_idx);
		pb(data, 1);
	}
	sort_three(data);
	while (data->b.size > 0)
		pa(data, 1);
}
