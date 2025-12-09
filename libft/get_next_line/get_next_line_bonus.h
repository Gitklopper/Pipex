/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 20:31:38 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/01 19:27:41 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

//Includes 
# include <stdlib.h>
# include <unistd.h>
# include <stdint.h>

//struct
typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}		t_list;

//functions
char	*get_next_line(int fd);
int		ft_lstchr(t_list **list);
size_t	ft_len_newline(t_list **list);
void	ft_lstadd_back(t_list **lst, t_list *new);
void	ft_str_to_lst(t_list **list, char *buffer);
size_t	ft_get_strlcpy(char *dst, const char *src, size_t dstsize);

#endif
