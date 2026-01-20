/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 13:33:48 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:27:03 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * > Parcourt la chaîne s et construit une nouvelle chaîne où chaque caractère
 * > est remplacé par le résultat de f.
 *
 * - Alloue une nouvelle chaîne de la même longueur que s.
 * - Pour chaque position i, appelle f(i, s[i]) et stocke le caractère
 *   retourné dans la nouvelle chaîne.
 * - Termine la nouvelle chaîne par '\0'.
 *
 * Retourne un pointeur vers la chaîne créée ou NULL
 * si s ou f est NULL ou si l'allocation échoue.
 */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	char	*dst;
	size_t	slen;
	size_t	i;

	if (!s || !f)
		return (NULL);
	slen = ft_strlen(s) + 1;
	dst = malloc(slen * sizeof(char));
	if (!dst)
		return (NULL);
	i = 0;
	while (s[i])
	{
		dst[i] = f(i, s[i]);
		i++;
	}
	dst[i] = '\0';
	return (dst);
}
