/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:42:56 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/20 17:25:48 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	unsigned int	i;
	unsigned int	j;
	char			*p;

	i = 0;
	if (!s1 || !set)
		return (NULL);
	while (s1[i] && ft_strchr(set, s1[i]))
		i++;
	j = ft_strlen(s1);
	while (i < j && ft_strchr(set, s1[j - 1]))
		j--;
	p = ft_calloc(j - i + 1, sizeof(char));
	if (!p)
		return (NULL);
	return (ft_strlcpy(p, &s1[i], (j + 1) - i), p);
}

/* #include <stdio.h>

int	main(void)
{
	char *c = "         I love Kebap a lot.   ";
	char *d = " ";
	char *p = ft_strtrim(c, d);
	printf("%s", p);
	free (p);
	return (0);
} */