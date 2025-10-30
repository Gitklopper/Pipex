/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 21:24:25 by ombilica          #+#    #+#             */
/*   Updated: 2025/10/14 22:14:56 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <stdlib.h>

int	is_space(char c)
{
	if (c == 9 || c == 10 || c == 11 || c == 12 || c == 13 || c == ' ')
		return (1);
	return (0);
}

void	free_array(char **array)
{
	int	i;

	i = 0;
	while (array[i])
	{
		free (array[i]);
		i++;
	}
	free (array);
}

char	**fill_word(char **array, char *str, int row)
{
	int	i;
	int	j;

	i = 0;
	while (str[i])
	{
		while (is_space(str[i]))
			i++;
		if (!is_space(str[i]))
		{
			j = 0;
			while (!is_space(str[i + j]) && str[i + j])
				j++;
			array[row] = malloc(sizeof(char) * (j + 1));
			if (!array[row])
			{
				free_array(array);
				return (NULL);
			}
			ft_strlcpy(array[row++], str + i, j + 1);
			i += j;
		}
	}
	return (array);
}

int	word_count(char *str)
{
	int	i;
	int	words;

	words = 0;
	i = 0;
	while (str[i])
	{
		while (is_space(str[i]) && str[i])
			i++;
		if (!is_space(str[i]))
			words++;
		while (!is_space(str[i]) && str[i])
			i++;
	}
	return (words);
}

char	**ft_split(char *str)
{
	int		rows;
	char	**array;

	rows = word_count(str);
	array = malloc(sizeof(char *) * (rows + 1));
	if (!array)
		return (NULL);
	array[rows] = NULL;
	rows = 0;
	array = fill_word(array, str, rows);
	if (!array)
		return (NULL);
	return (array);
}

// #include <stdio.h>

// int	main(void)
// {
// 	int	j = 0;

// 	char **array = ft_split("  this is a test");
// 	if (!array)
// 	{
// 		free_array(array);
// 		return (0);
// 	}
// 	while (array[j])
// 	{
// 		printf("%s\n", array[j]);
// 		j++;
// 	}
// 	free_array(array);
// 	return (0);
// }