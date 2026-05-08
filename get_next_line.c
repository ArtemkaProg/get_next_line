#include "get_next_line.h"

void	polish_list(t_list **list)
{
	t_list	*clean_node;
	t_list	*last_node;
	int	i;
	int	k;
	char	*buf;

	buf = malloc(BUFFER_SIZE + 1);
	clean_node = malloc(sizeof(t_list));
	if (!clean_node || !buf)
		return ;
	last_node = find_last_node(*list);
	i = 0;
	while (last_node->str_buf[i] != '\0' &&
		last_node->str_buf[i] != '\n')
		i++;
	k = 0;
	while (last_node->str_buf[i] != '\0')
		buf[k++] = last_node->str_buf[++i];
	buf[k] = '\0';
	clean_node->str_buf = buf;
	clean_node->next = NULL;
	dealloc(list, clean_node, buf);
}

char	*get_line(t_list *list)
{
	int	str_len;
	char	*line;

	if (list == NULL)
		return (NULL);
	str_len = len_to_newline(list);
	line = malloc(str_len + 1);
	if (!line)
		return (NULL);
	copy_str(list, line);
	return (line);
}

void	append(t_list **list, char *buf)
{
	t_list	*new_node;
	t_list	*last_node;

	last_node = find_last_node(*list);
	new_node = malloc(sizeof(t_list));
	if (new_node == NULL)
		return ;
	if (last_node == NULL)
		*list = new_node;
	else
		last_node->next = new_node;
	new_node->str_buf = buf;
	new_node->next = NULL;
}

void	create_list(t_list **list, int fd)
{
	int	chars_read;
	char	*buf;

	while (!found_newline(*list))
	{
		buf = malloc(BUFFER_SIZE + 1);
		if (!buf)
			return ;
		chars_read = read(fd, buf, BUFFER_SIZE);
		if (chars_read <= 0)
		{
			free(buf);
			return ;
		}
		buf[chars_read] = '\0';
		append(list, buf);
	}
}

char	*get_next_line(int fd)
{
	static t_list *list = NULL;
	char	*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	create_list(&list, fd);
	if (list == NULL)
		return (NULL);
	next_line = get_line(list);
	if (!next_line)
		return (NULL);
	polish_list(&list);
	return (next_line);
}
