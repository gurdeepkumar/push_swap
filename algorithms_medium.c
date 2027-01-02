/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms_medium.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/02 12:02:05 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_sqrt(int n)
{
	int	i;

	if (n <= 0)
		return (0);
	i = 1;
	while ((long)i * i <= n)
		i++;
	return (i - 1);
}

static void	push_chunks_to_b(t_data *data, int chunk)
{
	int	i;

	i = 0;
	while (data->a.size > 0)
	{
		if (data->a.top->index <= i)
		{
			pb(data, 1);
			rb(data, 1);
			i++;
		}
		else if (data->a.top->index <= i + chunk)
		{
			pb(data, 1);
			i++;
		}
		else
			ra(data, 1);
	}
}

static void	push_back_to_a(t_data *data)
{
	int	target;
	int	pos;

	target = data->b.size - 1;
	while (data->b.size > 0)
	{
		pos = get_node_pos(&data->b, target);
		if (pos <= data->b.size / 2)
		{
			while (data->b.top->index != target)
				rb(data, 1);
		}
		else
		{
			while (data->b.top->index != target)
				rrb(data, 1);
		}
		pa(data, 1);
		target--;
	}
}

void	sort_medium(t_data *data)
{
	int	chunk;

	chunk = (ft_sqrt(data->a.size) * 15) / 10;
	push_chunks_to_b(data, chunk);
	push_back_to_a(data);
}
