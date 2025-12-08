/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 19:21:08 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/08 13:57:39 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Mandatory/pipex.h"

void	execute_command(char *av, char *envp[], char *row_of_envp[])
{
	char	*path;
	char	**command;

	command = ft_split(av);
	if (!command)
	{
		free_all(row_of_envp);
		exit_handler(2);
	}
	path = get_path(command[0], row_of_envp);
	if (!path)
	{
		free_all(command);
		free_all(row_of_envp);
		exit_handler(2);
	}
	if (execve(path, command, envp) == -1)
	{
		free_all(command);
		free_all(row_of_envp);
		free(path);
		perror(path);
		exit_handler(2);
	}
}

void	child_proccess(char *av[], int *pipefd, char *envp[])
{
	int		fd;
	char	**row_of_envp;

	fd = open_file(av[1], 1);
	if (fd < 0)
		exit_handler(3);
	row_of_envp = ft_split_char(get_correct_path("PATH", envp), ':');
	if (!row_of_envp)
	{
		perror("couldnt find envp");
		exit(127);
	}
	dup2(fd, 0);
	close(fd);
	dup2(pipefd[1], 1);
	close(pipefd[1]);
	close(pipefd[0]);
	execute_command(av[2], envp, row_of_envp);
}

void	second_proccess(char *av[], int *pipefd, char *envp[])
{
	int		fd;
	char	**row_of_envp;

	fd = open_file(av[4], 2);
	if (fd < 0)
		exit_handler(3);
	row_of_envp = ft_split_char(get_correct_path("PATH", envp), ':');
	if (!row_of_envp)
	{
		perror("couldnt find envp");
		exit(127);
	}
	dup2(fd, 1);
	close(fd);
	dup2(pipefd[0], 0);
	close(pipefd[0]);
	close(pipefd[1]);
	execute_command(av[3], envp, row_of_envp);
}

int	wake_up_children(char *av[], int *pipefd, char *envp[],
							int status1)
{
	pid_t	pid;
	pid_t	pid1;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		exit(-1);
	}
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		exit(-1);
	}
	if (pid == 0)
		child_proccess(av, pipefd, envp);
	pid1 = fork();
	if (pid1 == 0)
		second_proccess(av, pipefd, envp);
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(pid, NULL, 0);
	waitpid(pid1, &status1, 0);
	return (status1);
}

int	main(int ac, char *av[], char *envp[])
{
	int		pipefd[2];
	int		status1;
	int		exit_code;

	status1 = 0;
	exit_code = 0;
	if (ac == 5)
		status1 = wake_up_children(av, pipefd, envp, status1);
	if (!(ft_strncmp(av[1], "here_doc", 2)) && ac == 6)
		status1 = start_heredoc(ac, av, envp);
/* 	if (ac > 5)
		status1 = multiple_pipes(av, ac, envp, status1); */
	else
		exit_handler(-1);

	if (WIFEXITED(status1))
		exit_code = WEXITSTATUS(status1);
	else if (WIFSIGNALED(status1))
		exit_code = 128 + WTERMSIG(status1);
	else
		exit_code = 1;
	return (exit_code);
}
