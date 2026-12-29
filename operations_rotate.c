/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rotate.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:02:57 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_stack(t_stack *s)
{
	t_node	*first;

	if (!s || s->size < 2)
		return ;
	first = s->top;
	s->top = first->next;
	s->top->prev = NULL;
	first->next = NULL;
	first->prev = s->bottom;
	s->bottom->next = first;
	s->bottom = first;
}

void	ra(t_data *data, int print_op)
{
	rotate_stack(&data->a);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.ra++;
	}
	if (print_op)
		write(1, "ra\n", 3);
}

void	rb(t_data *data, int print_op)
{
	rotate_stack(&data->b);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.rb++;
	}
	if (print_op)
		write(1, "rb\n", 3);
}

void	rr(t_data *data, int print_op)
{
	rotate_stack(&data->a);
	rotate_stack(&data->b);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.rr++;
	}
	if (print_op)
		write(1, "rr\n", 3);
}
