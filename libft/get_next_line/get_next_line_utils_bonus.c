/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:30:40 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/01 19:29:02 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_get_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;

	i = 0;
	if (dstsize == 0)
	{
		while (src[i])
			i++;
		return (i);
	}
	while (i < dstsize - 1 && src[i])
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	while (src[i])
		i++;
	return (i);
}

int	ft_lstchr(t_list **list)
{
	size_t	index;

	while (*list)
	{
		index = 0;
		while ((*list)->content[index])
		{
			if ((*list)->content[index] == '\n')
				return (1);
			index++;
		}
		list = &((*list)->next);
	}
	return (0);
}

void	ft_str_to_lst(t_list **list, char *buffer)
{
	t_list	*new_node;
	char	*copy_buffer;
	size_t	len;

	len = 0;
	new_node = NULL;
	while (buffer[len] != '\n' && buffer[len])
		len++;
	if (buffer[len] == '\n')
		len++;
	copy_buffer = malloc(len + 1);
	if (!copy_buffer)
		return ;
	new_node = malloc(sizeof(t_list));
	if (!new_node)
	{
		free (copy_buffer);
		return ;
	}
	ft_get_strlcpy(copy_buffer, buffer, len + 1);
	new_node->content = copy_buffer;
	new_node->next = NULL;
	ft_lstadd_back(list, new_node);
}

size_t	ft_len_newline(t_list **list)
{
	size_t	length;
	size_t	index;

	length = 0;
	while (*list)
	{
		index = 0;
		while ((*list)->content[index])
		{
			if ((*list)->content[index] == '\n')
				return (++length);
			index++;
			length++;
		}
		list = &((*list)->next);
	}
	return (length);
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	if (!lst || !new)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	while (*lst)
		lst = &((*lst)->next);
	*lst = new;
}
