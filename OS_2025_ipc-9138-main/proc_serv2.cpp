#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>

int main(int argc,char* argv[])
{
	printf("Server 2 is turn on[%d] : Port = %s.\n",getpid(),argv[1]);

	printf("Server 2 create socket.\n");
	int sockfd = socket(AF_INET,SOCK_DGRAM,0);
	if(sockfd < 0)
	{
		kill(getppid(), SIGUSR2);
		perror("Server 2 socket creatin error!");
	}

	int flag = 1;
	setsockopt(sockfd,SOL_SOCKET,SO_REUSEADDR,(const void*)&flag,sizeof(int));

	printf("Server 2 internet adress creating.\n");
	struct sockaddr_in servAddr;
	bzero((char*)&servAddr,sizeof(servAddr));
	servAddr.sin_family = AF_INET;
	inet_pton(AF_INET,"127.0.0.1",&servAddr.sin_addr.s_addr);
	servAddr.sin_port = htons((unsigned short)atoi(argv[1]));

	printf("Server 2 socket connecting adress and port.\n");
	if(bind(sockfd,(struct sockaddr*)&servAddr,sizeof(servAddr)) < 0)
	{
		kill(getppid(), SIGUSR2);
		perror("Server 2 bind error!");
	}

	int fileID = open("serv2.txt",O_CREAT|O_WRONLY,0666);
	if(fileID < 0)
	{
		kill(getppid(), SIGUSR2);
		perror("Server 2 opening serv2.txt failed!");
	}
	kill(getppid(),SIGUSR1);

	printf("Server 2 starts earn data a write them.\n");
	struct sockaddr_in client;
	socklen_t clientLen = sizeof(struct sockaddr_in);
	char buffer[151]={'\0'};
	int j = 0;
	while(true)
	{
		if(j >= 10)
			break;

		if(recvfrom(sockfd,buffer,151,0,(struct sockaddr*)&client,&clientLen) < 0)
		{
			kill(getppid(), SIGUSR2);
			perror("Server 2 earning data error!");
		}
		if(write(fileID,&buffer,strlen(buffer)) < 0)
		{
			kill(getppid(), SIGUSR2);
			perror("Server 2 writing error!");
		}
		if(write(fileID,"\n",1)<0)
		{
			kill(getppid(), SIGUSR2);
			perror("Server 2 writing error!");
		}

		printf("Server 2 wrote:%s.\n",buffer);
		j++;
	}
	kill(getppid(), SIGUSR2);

	return 0;
}