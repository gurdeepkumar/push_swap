/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rev_rotate.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:03:08 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rev_rotate_stack(t_stack *s)
{
	t_node	*last;

	if (!s || s->size < 2)
		return ;
	last = s->bottom;
	s->bottom = last->prev;
	s->bottom->next = NULL;
	last->prev = NULL;
	last->next = s->top;
	s->top->prev = last;
	s->top = last;
}

void	rra(t_data *data, int print_op)
{
	rev_rotate_stack(&data->a);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.rra++;
	}
	if (print_op)
		write(1, "rra\n", 4);
}

void	rrb(t_data *data, int print_op)
{
	rev_rotate_stack(&data->b);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.rrb++;
	}
	if (print_op)
		write(1, "rrb\n", 4);
}

void	rrr(t_data *data, int print_op)
{
	rev_rotate_stack(&data->a);
	rev_rotate_stack(&data->b);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.rrr++;
	}
	if (print_op)
		write(1, "rrr\n", 4);
}
