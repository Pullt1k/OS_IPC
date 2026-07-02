#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/ipc.h>
#include <fcntl.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <signal.h>
#include <sys/types.h>
#include <errno.h>

static int sem_v(int sem);
static int sem_p(int sem);

int main(int argc,char *argv[])
{
    printf("D succsesfully created.\n");
	kill(getppid(),SIGUSR1);

	printf("Procces D create socket.\n");
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
   	if(sockfd < 0)
	{
		kill(getppid(), SIGUSR2);
        perror("Procces D socket missing!");
	}

	struct hostent* serv;
	serv = gethostbyname("127.0.0.1");
	if(serv == NULL)
	{
		kill(getppid(), SIGUSR2);
		perror("Host not found");exit(0);
	}

	struct sockaddr_in servAddr;
	bzero((char*)&servAddr,sizeof(servAddr));
	servAddr.sin_family = AF_INET;
	inet_pton(AF_INET,"127.0.0.1",&servAddr.sin_addr.s_addr);
	servAddr.sin_port = htons(atoi(argv[3]));

	printf("Procces D create connection.\n");
	if(connect(sockfd,(struct sockaddr*)&servAddr,sizeof(servAddr)) < 0)
	{
		kill(getppid(), SIGUSR2);
        perror("Procces D didnt connected to server!");
	}
	printf("Procces D sends.\n");

	char*sharedMem = (char *)shmat(atoi(argv[1]), NULL, 0);
	char buffer[256]={'\0'};
    while(true)
	{
		if(!sem_v(atoi(argv[2])))
		{
			exit(EXIT_FAILURE);
		}

		strcpy(buffer, sharedMem);
        printf("%s\n",buffer);
		write(sockfd, buffer, (int)strlen(buffer)+1);
		memset(buffer,'\0', sizeof(buffer));

		if(!sem_p(atoi(argv[2])))
		{
			kill(getppid(), SIGUSR2);
			exit(EXIT_FAILURE);
		}

		sleep(1);
	}
    return 0;
}

static int sem_v(int sem)
{
struct sembuf semaforS;
	semaforS.sem_op = 1;
	semaforS.sem_num = 0;
	semaforS.sem_flg = SEM_UNDO;
	if(semop(sem, &semaforS, 1) == -1)
	{
		kill(getppid(), SIGUSR2);
		perror("Traffic light error!");
		return (0);
	}
	return (1);
}

static int sem_p(int sem)
{
	struct sembuf semaforS;
	semaforS.sem_op = -1;
	semaforS.sem_num = 1;
	semaforS.sem_flg = SEM_UNDO;
	if(semop(sem, &semaforS, 1) == -1)
	{
		kill(getppid(), SIGUSR2);
		perror("traffic light blockingh error!");
		return (0);
	}
	return (1);
}