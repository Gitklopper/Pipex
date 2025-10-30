/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Multiple_pipes.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 04:04:46 by ombilica          #+#    #+#             */
/*   Updated: 2025/10/27 16:05:10 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Mandatory/pipex.h"

int	decide_which_action(d_pipex get_dat_data)
{
	if (get_dat_data.ac <= 5)
		exit_handler(-1);
	if (get_dat_data.ac >= 6)
	{
		if (ft_strncmp(get_dat_data.av[1], "here_doc", 8) == 0 || ft_strncmp(get_dat_data.av[2], "<<", 2) == 0)
			get_dat_data.status1 = here_doc(get_dat_data);
		else
			get_dat_data.status1 = wake_more_children_up(get_dat_data);
	}
	return (get_dat_data.status1);
}

int	wake_more_children_up(d_pipex get_dat_data)
{
	int		cycles;
	int		command_count;

	command_count = 2;
	while (command_count <= get_dat_data.ac - 2)
	{
		if (pipe(get_dat_data.pipefd) == -1)
		{
			perror("pipe");
			exit(-1);
		}
		get_dat_data.status1 = time_to_wake_up(get_dat_data, command_count);
		if (get_dat_data.status1 < 0)
			return (get_dat_data.status1);
		command_count++;
	}
	return (NULL);
}

int	time_to_wake_up(d_pipex get_dat_data, int command_count)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		exit(-1);
	}
	if (pid == 0)
		child_process(get_dat_data, command_count);
	close(get_dat_data.pipefd[0]);
	close(get_dat_data.pipefd[1]);
	waitpid(pid, &get_dat_data.status1, 0);
	return (get_dat_data.status1);
}
