/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms_small.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/02 12:35:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/02 12:35:00 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	bring_min_to_top(t_data *data)
{
	int	min_pos;

	min_pos = get_node_pos(&data->a, get_min_index(&data->a));
	if (min_pos <= data->a.size / 2)
	{
		while (min_pos-- > 0)
			ra(data, 1);
	}
	else
	{
		while (min_pos++ < data->a.size)
			rra(data, 1);
	}
}

void	sort_three(t_data *data)
{
	int	first;
	int	second;
	int	third;

	first = data->a.top->index;
	second = data->a.top->next->index;
	third = data->a.bottom->index;
	if (first > second && second < third && first < third)
		sa(data, 1);
	else if (first > second && second > third)
	{
		sa(data, 1);
		rra(data, 1);
	}
	else if (first > second && first > third)
		ra(data, 1);
	else if (first > third)
		rra(data, 1);
	else if (second > third)
	{
		sa(data, 1);
		ra(data, 1);
	}
}

void	sort_five(t_data *data)
{
	while (data->a.size > 3)
	{
		bring_min_to_top(data);
		pb(data, 1);
	}
	sort_three(data);
	while (data->b.size > 0)
		pa(data, 1);
}
