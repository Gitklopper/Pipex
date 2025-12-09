/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:14:44 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/15 17:59:28 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char			*p;

	if (!s1 || !s2)
		return (NULL);
	p = (char *)ft_calloc(ft_strlen(s1)
			+ ft_strlen(s2) + 1, sizeof(char));
	if (!p)
		return (NULL);
	ft_strlcpy(p, s1, ft_strlen(s1) + 1);
	ft_strlcpy(&p[ft_strlen(s1)], s2, ft_strlen(s2) + 1);
	return (p);
}

/* #include <stdio.h>

int	main(void)
{
	char *c = NULL;
	char *d = NULL;
	char *p;
	p = ft_strjoin(c, d);
	printf("%s", p);
	free(p);
	return (0);
} */