/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms_small.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/02 13:41:10 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/02 14:04:23 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_data *data)
{
	int	first;
	int	second;
	int	third;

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

static void	sort_five(t_data *data)
{
	while (data->a.size > 3)
		push_min_to_b(data);
	sort_three(data);
	while (data->b.size > 0)
		pa(data, 1);
}

void	sort_small(t_data *data)
{
	if (data->a.size == 2)
		sa(data, 1);
	else if (data->a.size == 3)
		sort_three(data);
	else
		sort_five(data);
}
