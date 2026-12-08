/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkonop@learner.42.tech <jkonop@learner.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:41:56 by jkonop            #+#    #+#             */
/*   Updated: 2026/12/08 16:05:52 by jkonop@lear      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_before(t_request a, t_request b)
{
	if (a.priority != b.priority)
		return (a.priority < b.priority);
	return (a.ticket < b.ticket);
}

static void	swap_requests(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_push(t_heap *heap, t_request req)
{
	int	i;

	i = heap->size;
	heap->items[i] = req;
	heap->size++;
	while (i > 0 && is_before(heap->items[i], heap->items[(i - 1) / 2]))
	{
		swap_requests(&heap->items[i], &heap->items[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
}

t_request	heap_pop(t_heap *heap)
{
	t_request	first;
	int			i;
	int			smallest;

	first = heap->items[0];
	heap->size--;
	heap->items[0] = heap->items[heap->size];
	i = 0;
	while (1)
	{
		smallest = i;
		if (2 * i + 1 < heap->size
			&& is_before(heap->items[2 * i + 1], heap->items[smallest]))
			smallest = 2 * i + 1;
		if (2 * i + 2 < heap->size
			&& is_before(heap->items[2 * i + 2], heap->items[smallest]))
			smallest = 2 * i + 2;
		if (smallest == i)
			return (first);
		swap_requests(&heap->items[i], &heap->items[smallest]);
		i = smallest;
	}
}
