/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms_small.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:07:09 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_data *data)
{
	int	first;
	int	second;
	int	third;

	if (data->a.size != 3 || stack_is_sorted(&data->a))
		return ;
	first = data->a.top->value;
	second = data->a.top->next->value;
	third = data->a.bottom->value;
	if (first > second && second < third && first < third)
		sa(data, 1);
	else if (first > second && second > third)
	{
		sa(data, 1);
		rra(data, 1);
	}
	else if (first > second && second < third && first > third)
		ra(data, 1);
	else if (first < second && second > third && first < third)
	{
		sa(data, 1);
		ra(data, 1);
	}
	else if (first < second && second > third && first > third)
		rra(data, 1);
}

static void	push_min_to_b(t_data *data)
{
	int	min_idx;
	int	pos;

	min_idx = get_min_index(&data->a);
	pos = get_node_pos(&data->a, min_idx);
	if (pos <= data->a.size / 2)
	{
		while (data->a.top->index != min_idx)
			ra(data, 1);
	}
	else
	{
		while (data->a.top->index != min_idx)
			rra(data, 1);
	}
	pb(data, 1);
}

void	sort_five(t_data *data)
{
	while (data->a.size > 3)
		push_min_to_b(data);
	sort_three(data);
	while (data->b.size > 0)
		pa(data, 1);
}
