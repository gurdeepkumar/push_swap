/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms_complex.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:08:04 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(int size)
{
	int	max_bits;

	max_bits = 0;
	while (((size - 1) >> max_bits) != 0)
		max_bits++;
	return (max_bits);
}

void	sort_complex(t_data *data)
{
	int	max_bits;
	int	size;
	int	bit;
	int	j;

	size = data->a.size;
	max_bits = get_max_bits(size);
	bit = 0;
	while (bit < max_bits)
	{
		if (stack_is_sorted(&data->a) && data->b.size == 0)
			break ;
		j = 0;
		while (j < size)
		{
			if (((data->a.top->index >> bit) & 1) == 1)
				ra(data, 1);
			else
				pb(data, 1);
			j++;
		}
		while (data->b.size > 0)
			pa(data, 1);
		bit++;
	}
}
