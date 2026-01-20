/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 22:01:35 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:27:11 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** > Compare 's1' et 's2' sur au plus 'n' caractères.
** - Avance dans les deux chaînes tant que 'n' > 0 et 
** que les caractères sont égaux.
** - Si on a comparé 'n' caractères sans différence (donc ca match) on renvoie 0.
** - Sinon, renvoie la différence numérique entre les deux caractères 
** à la première divergence.
*/

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	while (n && *s1 && *s1 == *s2)
	{
		s1++;
		s2++;
		n--;
	}
	if (n == 0)
		return (0);
	return ((unsigned char) *s1 - (unsigned char) *s2);
}
