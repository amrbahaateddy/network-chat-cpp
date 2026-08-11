#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

using namespace std;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

    // 1. Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // 2. Allow port reuse
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(8080);       

    // 3. Bind
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        return -1;
    }

    // 4. Listen
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        return -1;
    }

    cout << "SERVER: Waiting for client to connect..." << endl;

    // 5. Accept client connection
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
    if (new_socket < 0) {
        perror("Accept failed");
        return -1;
    }

    cout << "SERVER: Client connected! Ready to chat." << endl;

    // 6. Chat loop
    string reply;
    while (true) {
        memset(buffer, 0, sizeof(buffer));

        // Read message from client
        int valread = read(new_socket, buffer, sizeof(buffer) - 1);
        if (valread <= 0) {
            cout << "\nClient disconnected." << endl;
            break;
        }

        cout << "Client: " << buffer << endl;

        // Prompt server user for a response
        cout << "Server Response: ";
        getline(cin, reply);

        // Send reply to client
        send(new_socket, reply.c_str(), reply.length(), 0);
    }

    close(new_socket);
    close(server_fd);
    return 0;
}