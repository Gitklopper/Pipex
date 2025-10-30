/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:40:08 by ombilica          #+#    #+#             */
/*   Updated: 2025/10/30 18:32:12 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <stdlib.h>
# include <unistd.h>
# include <sys/wait.h>
# include <stdio.h>
# include <string.h>
# include <errno.h>
# include <fcntl.h>
# include "../libft/libft.h"

//Mandatory part

char	**ft_split(char *str);
char	*get_correct_path(char *name, char *envp[]);
char	*get_path(char *command, char *row_of_envp[]);
void	exit_handler(int exit_code);
void	free_all(char **array);
void	execute_command(d_pipex get_dat_data, char *row_of_envp[]);
void	child_proccess(char *av[], int *pipefd, char *envp[]);
void	parent_proccess(char *av[], int *pipefd, char *envp[]);
int		open_file(char *str, int input_or_output);
int		wake_up_children(d_pipex get_dat_data);

//Bonus part
int		wake_more_children_up(char *av[], int pipefd, char *envp[], int status1);

//struct for bonus

typedef struct s_pipex
{
	int		ac;
	int		*pipefd[2];
	char	**av;
	char	**envp;
	int		status1;
	int		fd[2];
}		d_pipex;

#endif