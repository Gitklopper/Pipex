/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 16:09:50 by ombilica          #+#    #+#             */
/*   Updated: 2025/11/09 23:13:48 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Mandatory/pipex.h"

// ./pipex file1 cmd1 cmd2 cmd3 cmd4 file2

void	heredoc_child_proccess(char *av[], int *pipefd, char *envp[], int tmp_fd)
{
	char	**row_of_envp;

	row_of_envp = ft_split_char(get_correct_path("PATH", envp), ':');
	if (!row_of_envp)
	{
		perror("couldnt find envp");
		exit(127);
	}
	dup2(tmp_fd, 0);
	close(tmp_fd);
	dup2(pipefd[1], 1);
	close(pipefd[1]);
	close(pipefd[0]);
	execute_command(av[3], envp, row_of_envp);
}

int	heredoc_open_file(char *str, int input_or_output)
{
	int	fd;

	if (input_or_output == 1)
		fd = open(str, O_RDONLY);
	if (input_or_output == 2)
		fd = open(str, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd < 0)
	{
		perror(str);
		exit_handler(0);
	}
	return (fd);
}

void	heredoc_second_proccess(char *av[], int *pipefd, char *envp[])
{
	int		fd;
	char	**row_of_envp;

	fd = heredoc_open_file(av[5], 2);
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
	execute_command(av[4], envp, row_of_envp);
}

int	heredoc_wake_up_children(char *av[], d_pipex data, char *envp[],
							int status1)
{
	pid_t	pid;
	pid_t	pid1;

	if (pipe(data.pipefd) == -1)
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
		heredoc_child_proccess(av, data.pipefd, envp, data.fd[0]);
	pid1 = fork();
	if (pid1 == 0)
		heredoc_second_proccess(av, data.pipefd, envp);
	close(data.pipefd[0]);
	close(data.pipefd[1]);
	close(data.fd[0]);
	waitpid(pid, NULL, 0);
	waitpid(pid1, &status1, 0);
	return (status1);
}

int	start_heredoc(int ac, char *av[], char *envp[])
{
	d_pipex	data;
	int		exit_code;

	exit_code = 0;
	data.ac = ac;
	data.av = av;
	data.envp = envp;
	data.status1 = 0;
	if (!(ft_strncmp(data.av[1], "here_doc", 2)) && ac == 6)
	{
		data.fd[0] = here_doc(data);
		if (data.fd[0] < 0)
			return (-1);
		data.status1 = heredoc_wake_up_children(data.av, data, data.envp, data.status1);
		if (WIFEXITED(data.status1))
			exit_code = WEXITSTATUS(data.status1);
		else if (WIFSIGNALED(data.status1))
			exit_code = 128 + WTERMSIG(data.status1);
		else
			exit_code = 1;
	}
	return (exit_code);
}
