#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    int inicial, com_filho, final;
	pid_t pid;

	printf("=== Teste get_proc_count() ===\n");

	inicial = get_proc_count();

	if (inicial < 0) {
		perror("Erro ao chamar get_proc_count");
		return EXIT_FAILURE;
	}

	printf("Processos antes: %d\n", inicial);

	pid = fork();

	if (pid < 0) {
		perror("Erro ao criar processo filho");
		return EXIT_FAILURE;
	}

	if (pid == 0) {
		sleep(2);
		exit(EXIT_SUCCESS);
	}

	com_filho = get_proc_count();
	printf("Processos com filho: %d\n", com_filho);

	wait(NULL);

	final = get_proc_count();
	printf("Processos depois: %d\n", final);

	return EXIT_SUCCESS;
}

