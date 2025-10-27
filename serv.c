#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
#include <signal.h>    // for signal handling
#include <unistd.h>    // for close()
#include "list.h"

#define PORT 9001
#define ACK "ACK: "

// Global variables for signal handler
list_t *mylist = NULL;
int servSockD = -1;
int clientSocket = -1;

// Signal handler for graceful termination (Ctrl-C)
void signal_handler(int signum) {
    printf("\nShutting down server gracefully...\n");
    
    // Free the list if it exists
    if (mylist != NULL) {
        list_free(mylist);
        printf("List memory freed.\n");
    }
    
    // Close sockets
    if (clientSocket != -1) {
        close(clientSocket);
        printf("Client socket closed.\n");
    }
    if (servSockD != -1) {
        close(servSockD);
        printf("Server socket closed.\n");
    }
    
    printf("Server terminated.\n");
    exit(0);
}

int main(int argc, char const* argv[]) 
{ 
    int n, val, idx;
    
    // string store data to recv/send to/from client 
    char buf[1024];
    char sbuf[1024];
    char* token;

    // define server address 
    struct sockaddr_in servAddr; 
    
    // Register signal handler for SIGINT (Ctrl-C)
    signal(SIGINT, signal_handler);

    // create server socket similar to what was done in 
    // client program 
    servSockD = socket(AF_INET, SOCK_STREAM, 0); 
    
    if (servSockD < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
  
    // bind socket to the specified IP and port 
    if (bind(servSockD, (struct sockaddr*)&servAddr, sizeof(servAddr)) < 0) {
        perror("Bind failed");
        close(servSockD);
        exit(1);
    }
  
    // listen for connections 
    if (listen(servSockD, 1) < 0) {
        perror("Listen failed");
        close(servSockD);
        exit(1);
    }
    
    printf("Server listening on port %d...\n", PORT);
  
    // integer to hold client socket. 
    clientSocket = accept(servSockD, NULL, NULL);
    
    if (clientSocket < 0) {
        perror("Accept failed");
        close(servSockD);
        exit(1);
    }
    
    printf("Client connected!\n");

    mylist = list_alloc();  // create the list

    while(1){
        // Clear buffers
        memset(buf, '\0', 1024);
        memset(sbuf, '\0', 1024);
        
        // recvs messages from client socket 
        n = recv(clientSocket, buf, sizeof(buf), 0);
        
        // Check if client disconnected
        if (n <= 0) {
            printf("Client disconnected.\n");
            break;
        }
        
        buf[n] = '\0';

        if(n > 0){
            token = strtok(buf, " ");
    
            if(strcmp(token,"exit") == 0){
                list_free(mylist);
                mylist = NULL;
                sprintf(sbuf, "Server shutting down.");
                send(clientSocket, sbuf, sizeof(sbuf), 0);
                close(clientSocket);
                close(servSockD);
                exit(0);
            }
            else if(strcmp(token,"get_length") == 0){
                val = list_length(mylist);
                sprintf(sbuf,"%s%d", "Length = ", val);
            }
            else if(strcmp(token,"add_front") == 0){
                token = strtok(NULL, " ");  // get next token (value)
                val = atoi(token);
                list_add_to_front(mylist,val);
                sprintf(sbuf,"%s%d", ACK, val);
            }
            else if(strcmp(token,"add_back") == 0){
                token = strtok(NULL, " ");  // get next token (value)
                val = atoi(token);
                list_add_to_back(mylist,val);
                sprintf(sbuf,"%s%d", ACK, val);
            }
            else if(strcmp(token,"add_position") == 0){
                token = strtok(NULL, " ");  // get index
                idx = atoi(token);
                token = strtok(NULL, " ");  // get value
                val = atoi(token);
                list_add_at_index(mylist, idx, val);
                sprintf(sbuf,"%s%d at index %d", ACK, val, idx);
            }
            else if(strcmp(token,"remove_front") == 0){
                val = list_remove_from_front(mylist);
                sprintf(sbuf,"%s%d", "Removed: ", val);
            }
            else if(strcmp(token,"remove_back") == 0){
                val = list_remove_from_back(mylist);
                sprintf(sbuf,"%s%d", "Removed: ", val);
            }
            else if(strcmp(token,"remove_position") == 0){
                token = strtok(NULL, " ");
                idx = atoi(token);
                val = list_remove_at_index(mylist,idx);
                sprintf(sbuf,"%s%d", "Removed: ", val);
            }
            else if(strcmp(token,"get") == 0){
                token = strtok(NULL, " ");
                idx = atoi(token);
                val = list_get_elem_at(mylist, idx);
                sprintf(sbuf,"%s%d", "Element at index: ", val);
            }
            else if(strcmp(token,"print") == 0){
                sprintf(sbuf,"%s", listToString(mylist));
            }
            else {
                sprintf(sbuf, "Unknown command: %s", token);
            }

            // send's messages to client socket 
            send(clientSocket, sbuf, sizeof(sbuf), 0);
        }
    }
    
    // Cleanup if we exit the loop
    if (mylist != NULL) {
        list_free(mylist);
    }
    close(clientSocket);
    close(servSockD);
  
    return 0; 
}