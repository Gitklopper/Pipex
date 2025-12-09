/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:30:37 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/01 19:28:44 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	ft_update_buffer(char *buffer, int fd)
{
	size_t	index;

	index = 0;
	if (fd < 0 || read(fd, buffer, 0) < 0)
	{
		while (buffer[index])
		{
			buffer[index] = '\0';
			index++;
		}
		return ;
	}
	while (buffer[index] && buffer[index] != '\n')
		index++;
	if (buffer[index] == '\n')
		index++;
	ft_get_strlcpy(buffer, buffer + index, BUFFER_SIZE + 1);
}

void	ft_free_list(t_list **list)
{
	t_list	*tmp_node;

	while (*list)
	{
		tmp_node = (*list)->next;
		free ((*list)->content);
		free (*list);
		*list = tmp_node;
	}
	*list = NULL;
}

char	*ft_lst_to_str(t_list **list)
{
	char	*line;
	size_t	length;
	size_t	str_index;
	size_t	lst_index;

	str_index = 0;
	length = ft_len_newline(list);
	line = malloc(length + 1);
	if (!line)
		return (0);
	while (*list)
	{
		lst_index = 0;
		while ((*list)->content[lst_index] && str_index < length)
		{
			line[str_index++] = (*list)->content[lst_index++];
		}
		list = &((*list)->next);
	}
	line[str_index] = '\0';
	return (line);
}

void	ft_gen_lst(char *buffer, t_list **list, int fd)
{
	int		length;

	if (buffer && *buffer)
	{
		ft_str_to_lst(list, buffer);
		if (ft_lstchr(list))
		{
			ft_update_buffer(buffer, fd);
			return ;
		}
	}
	while (!ft_lstchr(list))
	{
		length = read(fd, buffer, BUFFER_SIZE);
		if (length < 0 || !length)
		{
			buffer[0] = '\0';
			ft_update_buffer(buffer, fd);
			return ;
		}
		buffer[length] = '\0';
		ft_str_to_lst(list, buffer);
		if (ft_lstchr(list))
			ft_update_buffer(buffer, fd);
	}
}

char	*get_next_line(int fd)
{
	char		*get_line;
	t_list		*list;
	static char	buffer[1024][BUFFER_SIZE + 1];

	list = NULL;
	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (0);
	if ((read(fd, &get_line, 0)) < 0)
	{
		buffer[fd][0] = '\0';
		return (0);
	}
	ft_gen_lst(buffer[fd], &list, fd);
	get_line = ft_lst_to_str(&list);
	if (get_line == NULL)
		return (ft_free_list(&list), NULL);
	if (get_line[0] == '\0')
		return (free(get_line), ft_free_list(&list), NULL);
	return (ft_free_list(&list), get_line);
}
