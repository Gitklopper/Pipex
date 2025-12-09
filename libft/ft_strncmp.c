/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica.42heilbronn.de>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 12:38:37 by ombilica          #+#    #+#             */
/*   Updated: 2025/07/15 14:37:21 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *str, const char *str1, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if (str[i] != str1[i])
			return ((unsigned char)str[i] - (unsigned char)str1[i]);
		if (str[i] == '\0')
			return (0);
		i++;
	}
	return (0);
}
