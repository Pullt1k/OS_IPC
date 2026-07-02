#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>

int file,R1;
void handler(int signum);

int main(int argc, char* argv[])
{
    (void)signal(SIGUSR1,handler);
	file = open("p1.txt", O_RDONLY);
	R1 = atoi(argv[1]);

	printf("P1 succsesfully created.\n");
	kill(getppid(),SIGUSR1);

	while(1)
		sleep(5);
	return(0);
}

void handler(int signum)
{
    char input[151],buffer;
    int lenght = 0;

    while(1)
	{
    	read(file,&buffer,1);
    	if(buffer != '\n')
		{
    		input[lenght] = buffer;
    		input[lenght + 1] = '\0';
    		lenght++;
    	} else {
    		input[lenght] = buffer;
    		input[lenght + 1]= '\0';
    		break;
    	}
    }
    write(R1,input,strlen(input));
}
