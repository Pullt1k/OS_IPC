#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <signal.h>
#include <errno.h>

static int sem_v(int sem);
static int sem_p(int sem);

int main(int argc, char const *argv[])
{
	int pipe = atoi(argv[1]);
    char*sharedMem = (char *)shmat(atoi(argv[2]),NULL,0);
    int sem = atoi(argv[3]);
    char string[256] = {'\0'};

    printf("Procces T succsesfuly created.\n");
    kill(getppid(),SIGUSR1);

 	while(true)
	{
		int size = 0;
        char buffer;
		while(read(pipe,&buffer,1) > 0)
		{
			if(buffer == '\n')
                break;
			else {
				string[size] = buffer;
				string[size+1] = '\0';
				size++;
			}
		}
		if(!sem_v(sem))exit(EXIT_FAILURE);
		strcpy(sharedMem,string);
		if(!sem_p(sem))exit(EXIT_FAILURE);
	}
  return 0;
}

static int sem_v(int sem)
{
	struct sembuf semaforS;
	semaforS.sem_op = 1;
	semaforS.sem_num = 1;
	semaforS.sem_flg = SEM_UNDO;
	if(semop(sem, &semaforS, 1) == -1)
	{
		perror("Traffick light : leakage - error!");
		kill(getppid(), SIGUSR2);
		return (0);
	}
	return (1);
}

static int sem_p(int sem)
{
	struct sembuf semaforS;
	semaforS.sem_op = -1;
	semaforS.sem_num = 0;
	semaforS.sem_flg = SEM_UNDO;
	if(semop(sem, &semaforS, 1) == -1)
	{
		kill(getppid(), SIGUSR2);
		perror("Traffick light : blocking - error!");
		return (0);
	}
	return (1);
}