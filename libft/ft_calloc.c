/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 17:56:23 by marguima          #+#    #+#             */
/*   Updated: 2025/10/07 10:26:00 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Cette fonction alloue un bloc de mémoire de taille (count * size).
** Si l’un des paramètres vaut zéro, elle alloue seulement 1 octet.
** Elle vérifie aussi qu’il n’y a pas de dépassement de taille possible.
** La mémoire est ensuite allouée avec malloc et mise à zéro avec ft_bzero.
** Elle renvoie le pointeur vers la mémoire, ou NULL si l’allocation échoue.
*/

#include "libft.h"

void	*ft_calloc(size_t count, size_t size)
{
	void	*ptr;

	if (count == 0 || size == 0)
		return (malloc(0));
	if (count > SIZE_MAX / size)
		return (NULL);
	ptr = malloc(count * size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, count * size);
	return (ptr);
}
