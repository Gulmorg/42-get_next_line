*This project has been created as part of the 42 curriculum by udoganay*

# Description

The aim of this project is to write the get_next_line function that reads from a file descriptor one line at a time and return them. It should save its state and return the next available line on the given file descriptor on each subsequent call.

# Instructions

The prototype of the function is
```c
char	*get_next_line(int fd)
```

To use it, compile the sources alongside your project
```sh
cc -Wall -Wextra -Werror <your_source_files.c> get_next_line.c get_next_line_utils.c -o program
```
An optional `BUFFER_SIZE` flag can be set during compilation with `-D BUFFER_SIZE=n` flag to set the amount of bytes read by the read function.
```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 <your_source_files.c> get_next_line.c get_next_line_utils.c -o program
```

Then simply include the header file and call the function from your program
```c
#include "get_next_line.h"

int main(void)
{
	char	*line; 
	
	line = get_next_line(fd);
	...
}
```

# Resources

- Peers at 42
- Various man pages of functions used (read, malloc, etc.)
- The Linux Programming Interface by Michael Kerrisk
- No LLM or Generative AI was used during the creation of this project

# Algorithm

## Saving State
Them main difficulty of this project is to save state between the function calls to remember what line was returned previously, and to remember what the overflow bytes were to prepend to the line returned by the next call made by the user. This was done via using a static variable.

After each `read()` call, the program checks whether there is a newline character in the saved line. If there is, the line until (including) the newline is returned and the leftover is saved on the aforementioned static variable; if there isn't a newline, the file is simply read again.

## Handling Multiple Files
Another difficulty was to handle multiple files read simultaneously. To overcome this an array of size 1024 bytes (maximum amount of file descriptors allowed, including default ones) was created to have the file descriptor given by the user to act as an index number for the various leftover characters to be saved.

Another approach to this could be dynamically allocating memory and expanding/shrinking the needed memory. However; this seemed like a less optimal solution as it overcomplicated things a bit, and was also difficult to implement within the restrictions of the norm.