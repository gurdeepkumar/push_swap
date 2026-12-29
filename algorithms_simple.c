/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms_simple.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:11:57 by gukumar          ###   ########.fr       */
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

static int	is_circular_sorted(t_stack *s)
{
	t_node	*cur;
	int		min_idx;
	int		count;
	int		prev_val;

	if (!s || s->size <= 1)
		return (1);
	min_idx = get_min_index(s);
	cur = s->top;
	while (cur && cur->index != min_idx)
		cur = cur->next;
	count = 0;
	prev_val = cur->value;
	while (++count < s->size)
	{
		cur = cur->next;
		if (!cur)
			cur = s->top;
		if (prev_val > cur->value)
			return (0);
		prev_val = cur->value;
	}
	return (1);
}

void	sort_adaptive_low(t_data *data)
{
	int	min_idx;

	min_idx = get_min_index(&data->a);
	if (is_circular_sorted(&data->a))
	{
		bring_to_top_a(data, min_idx);
		return ;
	}
	sort_simple(data);
}
