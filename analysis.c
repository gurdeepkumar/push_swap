/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analysis.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2027/01/01 16:28:56 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static long	count_mistakes(t_stack *stack)
{
	t_node	*cur;
	t_node	*runner;
	long	mistakes;

	mistakes = 0;
	cur = stack->top;
	while (cur)
	{
		runner = cur->next;
		while (runner)
		{
			if (cur->value > runner->value)
				mistakes++;
			runner = runner->next;
		}
		cur = cur->next;
	}
	return (mistakes);
}

double	compute_disorder(t_stack *stack)
{
	long	mistakes;
	long	total_pairs;

	if (!stack || stack->size <= 1)
		return (0.0);
	mistakes = count_mistakes(stack);
	total_pairs = (long)stack->size * (stack->size - 1) / 2;
	return ((double)mistakes / (double)total_pairs);
}

void	assign_indices(t_stack *stack)
{
	t_node	*cur;
	t_node	*cmp;
	int		rank;

	if (!stack || stack->size == 0)
		return ;
	cur = stack->top;
	while (cur)
	{
		rank = 0;
		cmp = stack->top;
		while (cmp)
		{
			if (cmp->value < cur->value)
				rank++;
			cmp = cmp->next;
		}
		cur->index = rank;
		cur = cur->next;
	}
}
