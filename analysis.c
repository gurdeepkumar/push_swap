/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analysis.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 21:00:00 by gukumar           #+#    #+#             */
/*   Updated: 2026/12/28 21:06:15 by gukumar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static long	count_mistakes(int *arr, int size)
{
	long	mistakes;
	int		i;
	int		j;

	mistakes = 0;
	i = -1;
	while (++i < size - 1)
	{
		j = i + 1;
		while (j < size)
		{
			if (arr[i] > arr[j++])
				mistakes++;
		}
	}
	return (mistakes);
}

double	compute_disorder(t_stack *stack)
{
	int		*arr;
	long	mistakes;
	long	total_pairs;

	if (!stack || stack->size <= 1)
		return (0.0);
	arr = stack_to_array(stack);
	if (!arr)
		return (0.0);
	mistakes = count_mistakes(arr, stack->size);
	total_pairs = (long)stack->size * (stack->size - 1) / 2;
	free(arr);
	return ((double)mistakes / (double)total_pairs);
}

int	assign_indices(t_stack *stack)
{
	t_node	*cur;
	t_node	*cmp;
	int		rank;

	if (!stack || stack->size == 0)
		return (1);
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
	return (1);
}
