/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 20:40:52 by marguima          #+#    #+#             */
/*   Updated: 2025/09/30 05:49:56 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * Duplique une chaîne de caractères.
 * Je calcule la taille avec ft_strlen + 1 pour inclure le '\0'.
 * J’alloue avec malloc, je copie avec ft_strlcpy,
 * et je renvoie le nouveau pointeur.
 */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*dst;
	size_t	len;

	len = ft_strlen(s) + 1;
	dst = malloc(len * sizeof(char));
	if (!dst)
		return (NULL);
	ft_strlcpy(dst, s, len);
	return (dst);
}
