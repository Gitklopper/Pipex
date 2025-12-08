/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 21:15:54 by ombilica          #+#    #+#             */
/*   Updated: 2025/12/08 13:58:08 by ombilica         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Mandatory/pipex.h"

void	exit_handler(int exit_code)
{
	if (exit_code == 0)
	{
		perror("failed to open file");
		exit(1);
	}
	if (exit_code == 1)
	{
		perror("./pipex.c file1 cmd1 cmd2 file2");
		exit(127);
	}
	if (exit_code == 2)
	{
		perror("command is not valid");
		exit(127);
	}
	if (exit_code == 3)
	{
		perror("error with file");
		exit(126);
	}
	exit(0);
}

void	free_all(char **array)
{
	int	index;

	index = 0;
	if (!array)
		return ;
	while (array[index])
	{
		free(array[index]);
		index++;
	}
	free (array);
}

char	*get_correct_path(char *name, char *envp[])
{
	size_t		i;
	size_t		j;
	char		*path_finder;

	i = 0;
	while (envp[i])
	{
		j = 0;
		while (envp[i][j] && envp[i][j] != '=')
			j++;
		path_finder = ft_substr(envp[i], 0, j);
		if (!path_finder)
			return (NULL);
		if (ft_strncmp(name, path_finder, j) == 0
			&& ft_strlen(name) == j)
		{
			free(path_finder);
			return (envp[i] + j + 1);
		}
		free (path_finder);
		i++;
	}
	return (NULL);
}

char	*get_path(char *command, char *row_of_envp[])
{
	int		index;
	char	*path;
	char	*candidate;

	index = -1;
	while (row_of_envp[++index])
	{
		path = ft_strjoin(row_of_envp[index], "/");
		candidate = ft_strjoin(path, command);
		free(path);
		if (!candidate)
			return (NULL);
		if (access(candidate, F_OK | X_OK) == 0)
			return (candidate);
		free(candidate);
	}
	return (NULL);
}

int	open_file(char *str, int input_or_output)
{
	int	fd;

	if (input_or_output == 1)
		fd = open(str, O_RDONLY);
	if (input_or_output == 2)
		fd = open(str, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror(str);
		exit_handler(0);
	}
	return (fd);
}
