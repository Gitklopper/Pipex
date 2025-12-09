/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 00:07:00 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/17 19:12:56 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	unsigned int	i;
	unsigned int	size;
	char			*p;

	size = ft_strlen(s);
	i = 0;
	if (size <= start)
		return (ft_strdup(""));
	if (len > size - start)
		len = size - start;
	p = ft_calloc(len + 1, sizeof(char));
	if (!p)
		return (NULL);
	while (len--)
	{
		p[i] = s[start];
		start++;
		i++;
	}
	return (p);
}

/* #include <stdio.h>

int	main(void)
{
	char *c = "Hello World";
	char *p;
	p = ft_substr(c, 6, 10);
	printf("%s", p);
	return (0);
}
 */