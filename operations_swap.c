/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_swap.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:01:40 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_stack(t_stack *s)
{
	t_node	*first;
	t_node	*second;

	if (!s || s->size < 2)
		return ;
	first = s->top;
	second = first->next;
	first->next = second->next;
	if (second->next)
		second->next->prev = first;
	else
		s->bottom = first;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	s->top = second;
}

void	sa(t_data *data, int print_op)
{
	swap_stack(&data->a);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.sa++;
	}
	if (print_op)
		write(1, "sa\n", 3);
}

void	sb(t_data *data, int print_op)
{
	swap_stack(&data->b);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.sb++;
	}
	if (print_op)
		write(1, "sb\n", 3);
}

void	ss(t_data *data, int print_op)
{
	swap_stack(&data->a);
	swap_stack(&data->b);
	if (data->bench.enabled)
	{
		data->bench.total_ops++;
		data->bench.ss++;
	}
	if (print_op)
		write(1, "ss\n", 3);
}
