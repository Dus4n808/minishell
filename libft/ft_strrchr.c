/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 13:32:28 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:28:05 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** > Cherche la dernière occurrence du caractère 'c' dans la chaîne 's'.
** - Si 'c' vaut '\0', renvoie un pointeur vers la fin de la chaîne.
** - Parcourt la chaîne depuis la fin.
** - Renvoie un pointeur vers la dernière occurrence trouvée, ou NULL si absente.
*/

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int	i;

	i = ft_strlen(s);
	if ((char)c == '\0')
		return ((char *)(s + i));
	while (i--)
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
	}
	return (NULL);
}
