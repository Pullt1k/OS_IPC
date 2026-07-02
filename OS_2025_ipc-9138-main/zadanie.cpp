#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <cstring>

int proc_p1, proc_p2, proc_pr, proc_d, proc_t, proc_serv1, proc_serv2, proc_s;
int R1[2],R2[2];
char R1_in[100],R1_out[100],R2_in[100],R2_out[100],proc_p1_pid[100],proc_p2_pid[100];
int sem_S1,sem_S2;
char S1[100],S2[100];
int shrm_1, shrm_2;
char SM1[100],SM2[100];
char port_serv_1[100], port_serv_2[100];

void kill_all(int pid)
{
	kill(proc_p1, SIGKILL);
	kill(proc_p2, SIGKILL);
	kill(proc_pr, SIGKILL);
	kill(proc_d, SIGKILL);
	kill(proc_t, SIGKILL);
	kill(proc_serv1, SIGKILL);
	kill(proc_serv2, SIGKILL);
	kill(proc_s, SIGKILL);
}

void finished(int pid){printf("Continue on next procces\n");}

void make_pipes()
{
	pipe(R1);
	pipe(R2);

	int R1_in_int = dup(R1[0]);
	int R1_out_int = dup(R1[1]);
	int R2_in_int = dup(R2[0]);
	int R2_out_int = dup(R2[1]);

	sprintf(R1_in,"%d", R1_in_int);
	sprintf(R1_out,"%d", R1_out_int);
	sprintf(R2_in,"%d", R2_in_int);
	sprintf(R2_out,"%d", R2_out_int);
}

void make_p1()
{
	printf("Creating procces P1.\n");
	proc_p1 = fork();
	if(proc_p1 < 0)
	{
		perror("P1 failed to create!\n");
		kill(getpid(), SIGUSR2);
		exit(EXIT_FAILURE);
	} else if(proc_p1 == 0) {
		if((execl("proc_p1","proc_p1",R1_out,(char*)NULL)) < 0)
		{
			perror("Procces of creating p1 failed!");
			kill(getpid(), SIGUSR2);
			exit(EXIT_FAILURE);
		}
		exit(EXIT_SUCCESS);
	}
	pause();
}

void make_p2()
{
	printf("Creating procces P2.\n");
	proc_p2 = fork();
	if(proc_p2 < 0)
	{
		perror("P2 failed to create!\n");
		kill(getpid(), SIGUSR2);
		exit(EXIT_FAILURE);
	} else if(proc_p2 == 0) {
		if((execl("proc_p2","proc_p2",R1_out,(char*)NULL)) < 0)
		{
			perror("Procces of creating p2 failed!");
			kill(getpid(), SIGUSR2);
			exit(EXIT_FAILURE);
		}
		exit(EXIT_SUCCESS);
	}
	pause();
}

void make_pr()
{
	printf("Creating procces Pr.\n");
	proc_pr = fork();
	if(proc_pr < 0)
	{
		perror("Pr failed to create!\n");
		kill(getpid(), SIGUSR2);
		exit(EXIT_FAILURE);
	} else if(proc_pr == 0) {
		printf("Trying to creat procces pr.\n");
		sprintf(proc_p1_pid,"%d", proc_p1);
		sprintf(proc_p2_pid,"%d", proc_p2);
		if((execl("proc_pr","proc_pr",proc_p1_pid,proc_p2_pid,R1_in,R2_out,(char*)NULL)) < 0)
		{
			perror("Procces of creating pr failed!");
			kill(getpid(), SIGUSR2);
			exit(EXIT_FAILURE);
		}
		exit(EXIT_SUCCESS);
	}
	pause();
}

void make_sem()
{
	sem_S1 = semget(IPC_PRIVATE, 2, 0666 | IPC_CREAT);
	sem_S2 = semget(IPC_PRIVATE, 2, 0666 | IPC_CREAT);
    if(sem_S1 == -1 || sem_S2 == -1)
	{
		perror("Procces of creating traffic lights failed!");
		kill(getpid(), SIGUSR2);
		exit(EXIT_FAILURE);
	}

	semctl(sem_S1,0,SETVAL,0);
	semctl(sem_S1,1,SETVAL,0);
	semctl(sem_S2,0,SETVAL,0);
	semctl(sem_S2,1,SETVAL,0);

	sprintf(S1,"%d", sem_S1);
	sprintf(S2,"%d", sem_S2);
}

void make_shrm()
{
	shrm_1 = shmget(IPC_PRIVATE,256,0666|IPC_CREAT);
	shrm_2 = shmget(IPC_PRIVATE,256,0666|IPC_CREAT);
	if(shrm_1 == -1 && shrm_2 == -1)
	{
		perror("Procces of creating sharedMemory failed!");
		kill(getpid(), SIGUSR2);
		exit(EXIT_FAILURE);
	}

	sprintf(SM1,"%d", shrm_1);
	sprintf(SM2,"%d", shrm_2);
}

void make_T()
{
	proc_t = fork();
	if(proc_t < 0)
	{
		perror("Procces T failed to create!\n");
		kill(getpid(), SIGUSR2);
		exit(EXIT_FAILURE);
	}
	if(proc_t == 0)
	{
		if((execl("proc_t", "proc_t",R2_in,SM1,S1,(char*)NULL)) < 0)
		{
			perror("Procces of creating T failed!");
			kill(getpid(), SIGUSR2);
			exit(EXIT_FAILURE);
		}
		exit(EXIT_SUCCESS);
	}
	pause();
}

void make_s()
{
	proc_s = fork();
	if(proc_s < 0)
	{
		perror("Procces S failed to creat!\n");
		kill(getpid(), SIGUSR2);
		exit(EXIT_FAILURE);
	}
	if(proc_s == 0)
	{
		printf("Trying to creat procces S.\n");
		if((execl("proc_s", "proc_s",SM1,S1,SM2,S2, (char*)NULL)) < 0)
		{
			perror("Procces of creating S failed!");
			kill(getpid(), SIGUSR2);
			exit(EXIT_FAILURE);
		}
		exit(EXIT_SUCCESS);
	}
	pause();
}

void make_servers(char port_1[], char port_2[])
{
	strcpy(port_serv_1,port_1);
	strcpy(port_serv_2,port_2);
}

void make_d()
{
	proc_d = fork();
	if(proc_d == 0)
	{
		if((execl("proc_d","proc_d",SM2,S2,port_serv_1,(char*)NULL)) < 0)
		{
			perror("Procces of creeating D failed!");
			kill(getpid(), SIGUSR2);
		}
		exit(EXIT_SUCCESS);
	}
	if(proc_d <= -1)
	{
		perror("Procces of creating D failed!");
		kill(getpid(), SIGUSR2);
	}
	pause();
}

void make_serv1()
{
	proc_serv1 = fork();
	if(proc_serv1 == 0)
	{
		if((execl("proc_serv1","proc_serv1",port_serv_1,port_serv_2,(char*)NULL)) < 0)
		{
			perror("Procces of creating Serv1 failed!");
			kill(getpid(), SIGUSR2);
		}
		exit(EXIT_SUCCESS);
	}
	if(proc_serv1 <= -1)
	{
		perror("Procces of creating Serv1 failed!");
		kill(getpid(), SIGUSR2);
	}
	pause();
}

void make_serv2()
{
	proc_serv2 = fork();
	if(proc_serv2 == 0)
	{
		if((execl("proc_serv2","proc_serv2",port_serv_2,(char*)NULL))<0)
		{
			perror("Procces of creating Serv2 failed!");
			kill(getpid(), SIGUSR2);
		}
		exit(EXIT_SUCCESS);
	}
	if(proc_serv2 <= -1)
	{
		perror("Procces of creating Serv2 failed!");
		kill(getpid(), SIGUSR2);
	}
	pause();
}

int main(int argc, char* argv[])
{
	if(argc != 3)
		perror("Poorly run!");
	else
		printf("Zadanie is going on.\n");
   	(void)signal(SIGUSR2,kill_all);
	(void)signal(SIGUSR1,finished);

	make_pipes();
	make_servers(argv[1],argv[2]);
	make_sem();
	make_shrm();

	make_serv1();
	make_serv2();

	make_p1();
	make_p2();
	make_pr();

	make_T();
	make_s();
	make_d();
	pause();
    return 0;
}