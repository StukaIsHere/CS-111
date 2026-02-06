## UID: 006089840

## Pipe Up

The **Pipe Up** lab tries to emulate the piping feature in Linux; instead of using | to denote piping, we call a file and use Linux commands as arguments to pipe commands in order the arguments were given.

## Building

To build the program, run the following command in the terminal:
```shell
make
```
Make sure when you are building the program, you are running the command in the directory that contains both the Makefile and pipe.c file.

## Running

Using the example provided in the project specification, this in an example of how the program runs. The first command uitlizes the Linux piping command and its subsequent output is used as a reference for what the **Pipe Up** program should output. The second command and its subsequent output shows how the program emulates the Linux piping command.
```shell
cs111@cs111 Lab_1/lab1 (main *%) » ls | cat | wc
      6       6      51
cs111@cs111 Lab_1/lab1 (main *%) » ./pipe ls cat wc
      6       6      51
```

## Cleaning up

To clean up all the binary files, run the following command in the terminal:
```shell
make clean
```
Make sure when you are cleaning binary files, you are running the command in the directory that contains the Makefile.