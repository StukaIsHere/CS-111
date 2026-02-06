#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[])
{
	// Three cases: 0 arguments, program should exit with error
	// 1 argument, program should run with no piping (piping is unnecessary just to run one command)
	// > 1 argument, piping occurs

	// No arguments provided
	if (argc <= 1) {
		perror("At least one argument must be provided for the program to run");
		exit(EINVAL);
	}

	// Only one argument provided
	else if (argc == 2) {
		if (execlp(argv[1], argv[1], NULL) == -1) {
			perror("Failure to execute program specified in the argument line");
			exit(errno);
		}
	}

	// Piping needed
	else {
		
		int parent_pipe[2];
		int child_pipe[2];

		for (int i = 1; i < argc; i++) {
			if (i < argc - 1)
				pipe(child_pipe);

			int pid = fork();
			if (pid == -1) {
				perror("Failue to create child process");
				exit(errno);
			}

			if (pid == 0) {
				if (i > 1) {
					dup2(parent_pipe[0], 0);
					close(parent_pipe[0]);
				}

				if (i < argc - 1) {
					dup2(child_pipe[1], 1);
					close(child_pipe[1]);
				}

				close(child_pipe[0]);
				close(child_pipe[1]);

				if (execlp(argv[i], argv[i], NULL) == -1) {
					perror("Failure to execute program in the child process");
					exit(errno);
				}
			}

			else {
				int status;
				waitpid(pid, &status, 0);
				if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
					perror("Problem with child process");
					return WEXITSTATUS(status);
				}

				close(child_pipe[1]);

				if (i < (argc - 1)) {
					parent_pipe[0] = child_pipe[0];
					parent_pipe[1] = child_pipe[1];
				}
				else {
					close(parent_pipe[0]);
					close(parent_pipe[1]);
					close(child_pipe[0]);
					close(child_pipe[1]);
				}
			}
		}
	}

	return 0;
}
