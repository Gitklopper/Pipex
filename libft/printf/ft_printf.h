/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:31:15 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/01 19:19:40 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# if defined(__linux__)
#  define PTRNULL "(nil)"
#  define NPTRSIZE 5
# elif defined(__APPLE__)
#  define PTRNULL "0x0"
#  define NPTRSIZE 3
# endif

//INCLUDES
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdint.h>

//STRUCT
//left_justify, zero_padding, positive_sign [FLAGS]
//field_minimum [WIDTH]
//%[flags][width].[precision][length]specifier
/* typedef struct s_data
{
	int	zero_padding;
	int	left_justify;
	int	precision;
	int	field_minimum;
	int	positive_sign;
}		t_data; */

//FUNCTIONS
ssize_t	char_conv(char c);
ssize_t	string_conv(char *str);
int		ft_printf(const char *format, ...);
ssize_t	hexa_conv(unsigned int number);
ssize_t	uppercase_hexa_conv(unsigned int number);
ssize_t	unsigned_conv(unsigned int number);
ssize_t	pointer_conv(uintptr_t *ptr);
ssize_t	int_conv(int number);

//LIBFT FUNCTIONS
void	*ft_calloc(size_t count, size_t size);
char	*ft_itoa(int n);
void	*ft_memset(void *str, int c, size_t len);
ssize_t	ft_putchar_fd(char c, int fd);
ssize_t	ft_putstr_fd(char *s, int fd);

#endif