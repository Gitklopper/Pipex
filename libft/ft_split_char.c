/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_char.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 19:28:38 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/01 16:34:55 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	**ft_free(char **p, size_t j)
{
	while (j > 0)
		free(p[--j]);
	free (p);
	return (NULL);
}

static size_t	ft_delcnt(char *str, char c)
{
	size_t	i;
	size_t	count;

	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] != c)
		{
			count++;
			while (str[i] != c && str[i])
				i++;
		}
		else
			i++;
	}
	return (count);
}

static char	**ft_cutstr(char **p, char *str, char c, size_t row)
{
	size_t	i;
	char	*start;
	char	*end;

	i = 0;
	start = &str[i];
	while (i < row)
	{
		while (*start == c)
			start++;
		end = ft_strchr(start, c);
		if (end == NULL)
			end = start + ft_strlen(start);
		p[i] = ft_calloc((end - start) + 1, sizeof(char));
		if (!p[i])
			return (ft_free(p, i));
		ft_strlcpy(p[i], start, end - start + 1);
		if (*end == '\0')
			start = end;
		else
			start = end + 1;
		i++;
	}
	return (p);
}

char	**ft_split_char(char const *s, char c)
{
	char			*str;
	char			**p;
	size_t			row;

	if (!s)
		return (NULL);
	str = ft_strtrim(s, (char []){c, '\0'});
	if (!str)
		return (NULL);
	row = ft_delcnt(str, c);
	p = ft_calloc(row + 1, sizeof(char *));
	if (!p)
	{
		free (str);
		return (NULL);
	}
	if (!ft_cutstr(p, str, c, row))
	{
		free(str);
		return (NULL);
	}
	free (str);
	return (p);
}

/* #include <stdio.h>

int main(void)
{
	size_t	i;
	char **arr;	

	i = 0;
	// arr = ft_split("cchello unt cccccc in a seccbass kecap", 'c');
	arr = ft_split("split  ||this|for|me|||||!|", '|');
	if (arr == NULL) // !arr
	{
		return (1);
	}
	while (arr[i])
	{
		printf("%s\n", arr[i]);
		i++;
	}
	return (0);
} */