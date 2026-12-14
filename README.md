*This project has been created as part of the 42 curriculum by vduryee.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file
descriptor. The goal of the project is to learn how static variables work and
how to manage memory across several calls.

```c
char	*get_next_line(int fd);
```

- Each call returns the next line, including its `\n`. The last line of a file
  has no `\n` if the file does not end with one.
- It returns `NULL` when there is nothing left to read, or on error.
- The caller must `free` every returned line.

Only `read`, `malloc` and `free` are used.

## Instructions

The project is a function, not a program, so you need your own `main`.
Save this as `main.c` (or include it inside get_next_line.c):

```c
#include <stdio.h>
#include "get_next_line.h"

int main ()
{
	int 	fd;
	char	*line;
	int		i;
	fd = open("<file>.txt", O_RDONLY);
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
		{
			free(line);
			break ;
		}
		i = 0;
		while (line[i])
		{
			write(1, &line[i], 1);
			i++;
		}
		free(line);
	}
	close(fd);
	return (0);
}
```

Then compile and run it:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
	main.c get_next_line.c get_next_line_utils.c -o gnl
./gnl
```

`BUFFER_SIZE` is the number of bytes requested by each `read`. It can be changed
at compile time, and defaults to 10 if `-D BUFFER_SIZE` is not given.

## Algorithm

A single `read` rarely stops exactly at the end of a line: it may return part of
a line, or several lines. The text that was read but not yet returned is kept in
a static variable, the *stash*, which survives between calls.

1. **Check the stash.** If it already holds a `\n`, a line can be returned
   without reading.
2. **Read until a line is complete.** `read_line` reads `BUFFER_SIZE` bytes at a
   time and appends them to the stash, until the new chunk contains a `\n` or
   the end of the file is reached.
3. **Split the stash.** `save_line` copies everything up to and including the
   first `\n` into the returned line, and keeps the rest for the next call. If
   nothing is left, the stash is freed and set to `NULL`.

### Why this approach

- It reads only as much as needed to complete the current line, instead of
  loading the whole file.
- It works with any `BUFFER_SIZE`, since a line can span many reads and one read
  can hold many lines.
- Only the new chunk is searched for `\n`, because the older part of the stash
  is already known not to contain one.


## Files

| File | Content |
| --- | --- |
| `get_next_line.c` | Reading, line splitting and cleanup |
| `get_next_line_utils.c` | String helper functions |
| `get_next_line.h` | Prototypes and default `BUFFER_SIZE` |

## Resources

- `man 2 read`, `man 2 open`
- [Static variables in C](https://en.cppreference.com/w/c/language/static_storage_duration)


### Use of AI

Claude was used to review the code once a first version was written:

- testing with several `BUFFER_SIZE` values, Valgrind and simulated `malloc`
  failures;
- writing the draft of this README.