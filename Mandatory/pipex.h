/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:40:08 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/01 23:07:52 by ombilica         ###   ########.fr       */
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

//struct for bonus

typedef struct s_pipex
{
	int		ac;
	int		pipefd[2];
	int		heredoc[2];
	char	**av;
	char	**envp;
	int		status1;
	int		fd[2];
	char	*buffer;
}		d_pipex;

//Mandatory part

char	**ft_split(char *str);
char	*get_correct_path(char *name, char *envp[]);
char	*get_path(char *command, char *row_of_envp[]);
void	exit_handler(int exit_code);
void	free_all(char **array);
void	execute_command(char *av, char *envp[], char *row_of_envp[]);
void	child_proccess(char *av[], int *pipefd, char *envp[]);
void	parent_proccess(char *av[], int *pipefd, char *envp[]);
int		open_file(char *str, int input_or_output);
int		wake_up_children(char *av[], int *pipefd, char *envp[], int status1);

//Bonus part
int		multiple_pipes(char **av, int ac, char **envp, int status1);
int		here_doc(d_pipex data);
int		start_heredoc(int ac, char *av[], char *envp[]);

#endif