#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>

using namespace std;

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};

    //  Create client socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        cout << "\n Socket creation error \n";
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    //  Convert IPv4 address from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        cout << "\nInvalid address/ Address not supported \n";
        return -1;
    }

    // 
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        cout << "\nConnection Failed \n";
        return -1;
    }

    cout << "CLIENT: Connected! Type your message." << endl;

    //  Chat loop
    string message;
    while (true) {
        cout << "Your Message: ";
        getline(cin, message);

        if (message.empty()) continue;

        // Send message to server
        send(sock, message.c_str(), message.length(), 0);

        memset(buffer, 0, sizeof(buffer));

        // Read response from server
        int valread = read(sock, buffer, sizeof(buffer) - 1);
        if (valread <= 0) {
            cout << "\nServer disconnected." << endl;
            break;
        }

        cout << "Server says: " << buffer << endl;
    }

    close(sock);
    return 0;
}