#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
//including libraries needed
    
#define SOCK_PATH "socket"
//creating a socket object in order for programs to be able to communicate and exchange information

    int main(void)
    {
        int s, t, len, done, N, j;										//s and t and len vars are needed for socket communication. done is a var to determine when client exits to close communication. N is how many numbers the user wants to input. J is just a count variable for for loops
        struct sockaddr_un remote;										//struct needed for communication between sockets
        int Numbers[100];												//array that can hold up to 100 integers
        char str[20];													//array that can hold up to 20 characters
	
        if ((s = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
            perror("socket");
            exit(1);
        }

        printf("Trying to connect...\n");

        remote.sun_family = AF_UNIX;
        strcpy(remote.sun_path, SOCK_PATH);
        len = strlen(remote.sun_path) + sizeof(remote.sun_family);
        if (connect(s, (struct sockaddr *)&remote, len) == -1) {
            perror("connect");
            exit(1);
        }

        printf("Connected.\n");
        done = 0;
        do {
           	//printf("> ");
           	//fgets(Numbers, 100, stdin);
			printf("\nEnter how many numbers you want to send\n");
        	scanf("%d", &N);											//reading from user how many numbers they want to input
        	send(s, N, sizeof(int), 0);									//sending that N to server program
        
        	if (N>0) {													//if numbers are more than 0
        		printf("Enter the numbers you want to send\n");
        		for(j=0;j<N;j++) {										//for loop to read those numbers
        			scanf("%d", &Numbers[j]);
        		}
           		send(s, Numbers, N*sizeof(int), 0);						//sending that array of N numbers or actually the pointer to that array to server program
				t=recv(s, str, 20, 0);									//recieves an answer from server that stores it in the str array
				str[t]='\0';											//adds the terminating character to that string
				printf("I received the following message: %s", str);	//prints the string
           	}
           	if (N==0) done = 1;											//if the amount of numbers is 0 client continues to finish by changing done var to 1 in order to escape while loop

         } while (!done);

        close(s);														//terminating communication

        return 0;
    }
