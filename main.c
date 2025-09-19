#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main()
{	
	char *line;
	char *lastline;
	int fd;
	fd = open("yusuf.txt", O_RDONLY);
	if (fd < 0)
		return (0);
	lastline = NULL;
	while(1)
	{
		line = get_next_line(fd);
		
	}
}