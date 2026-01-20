/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 21:26:33 by marguima          #+#    #+#             */
/*   Updated: 2025/09/21 17:50:51 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Calcule la longueur d'une chaîne de caractères.
** - Parcourt la chaîne jusqu'au premier '\0'.
** - Renvoie le nombre de caractères lus (sans compter le '\0').
*/

#include "libft.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}
