#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "ThreadPool.h"
#include "Cache.h"
#include "ParsedRequest.h"

// Link with Ws2_32.lib for socket programming
#pragma comment(lib, "Ws2_32.lib")

// A simple function to handle client requests.
// This is where you would parse the request, check the cache,
// and forward the request to the destination server.
void handle_client(SOCKET clientSocket) {
    const int BUFFER_SIZE = 4096;
    char buffer[BUFFER_SIZE] = { 0 };

    // Receive the request from the client
    int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE, 0);
    if (bytesReceived > 0) {
        std::string requestStr(buffer, bytesReceived);
        std::cout << "----------------- REQUEST -----------------\n"
            << requestStr
            << "\n-------------------------------------------\n" << std::endl;

        // For now, just send a basic HTTP 501 Not Implemented response
        // In a full implementation, you'd parse the request and handle it.
        const char* response = "HTTP/1.1 501 Not Implemented\r\nContent-Length: 0\r\n\r\n";
        send(clientSocket, response, strlen(response), 0);
    }
    else {
        std::cerr << "recv failed or client disconnected." << std::endl;
    }

    // Close the client socket
    closesocket(clientSocket);
    std::cout << "Client socket closed." << std::endl;
}

int main(int argc, char* argv[]) {
    // --- 1. Argument Parsing ---
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        return 1;
    }
    int port = std::stoi(argv[1]);

    // --- 2. Initialize Winsock ---
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed: " << result << std::endl;
        return 1;
    }

    // --- 3. Create Server Socket ---
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // --- 4. Bind the Socket ---
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(listenSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    // --- 5. Listen for Connections ---
    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Proxy server listening on port " << port << "..." << std::endl;

    // --- 6. Create Thread Pool and Cache ---
    ThreadPool pool(8); // Pool of 8 worker threads
    Cache cache(100);  // Cache up to 100 items

    // --- 7. Main Accept Loop ---
    while (true) {
        SOCKET clientSocket = accept(listenSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
            closesocket(listenSocket);
            WSACleanup();
            return 1;
        }
        std::cout << "Client connected." << std::endl;

        // Enqueue the client handling task to be run by a worker thread
        pool.enqueue([clientSocket] { handle_client(clientSocket); });
    }

    // --- 8. Cleanup ---
    closesocket(listenSocket);
    WSACleanup();
    return 0;
}