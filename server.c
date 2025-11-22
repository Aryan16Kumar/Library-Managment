#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include "book.h"

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 4096

void send_response(SOCKET client_socket, const char *header, const char *body) {
    char response[BUFFER_SIZE];
    sprintf(response, "%sContent-Length: %d\r\n\r\n%s", header, (int)strlen(body), body);
    send(client_socket, response, strlen(response), 0);
}

void handle_request(SOCKET client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received <= 0) return;
    buffer[bytes_received] = 0;

    printf("Received Request:\n%s\n", buffer);

    // Parse Method and Path
    char method[10], path[100];
    sscanf(buffer, "%s %s", method, path);

    // CORS Headers
    char *cors_header = "HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Methods: GET, POST, OPTIONS\r\nContent-Type: application/json\r\n";

    if (strcmp(method, "OPTIONS") == 0) {
        send_response(client_socket, cors_header, "");
        return;
    }

    if (strcmp(method, "GET") == 0 && strcmp(path, "/books") == 0) {
        char *json = getAllBooksJSON();
        if (json) {
            send_response(client_socket, cors_header, json);
            free(json);
        } else {
            send_response(client_socket, cors_header, "[]");
        }
    } 
    else if (strcmp(method, "POST") == 0 && strncmp(path, "/add", 4) == 0) {
        // Parse body for JSON (Simplified: assuming body is at the end)
        char *body = strstr(buffer, "\r\n\r\n");
        if (body) {
            body += 4;
            int id, year, total;
            char title[100], author[100], isbn[100];
            
            // Very basic parsing - expects exact format or just simple values
            // For this demo, let's assume we parse query params or simple form data if easier, 
            // but let's try to parse a simple JSON object if possible or just use URL params for simplicity in C
            
            // Let's use URL parameters for simplicity in this raw C server if possible, or parse the body manually.
            // Parsing JSON in C without a library is hard. Let's assume the frontend sends data as query params for POST too for simplicity?
            // No, let's try to parse the body.
            
            // Example body: {"id":1, "title":"...", ...}
            // We will use sscanf with specific format if possible, or just manual tokenizing.
            // For robustness, let's use a simple manual parser or just sscanf.
            
            // Let's try to parse from the body string.
            // Note: This is fragile but works for the demo.
            sscanf(body, "{\"id\":%d", &id);
            
            // Find other fields manually
            char *t = strstr(body, "\"title\":\"");
            if(t) sscanf(t + 9, "%[^\"]", title);
            
            char *a = strstr(body, "\"author\":\"");
            if(a) sscanf(a + 10, "%[^\"]", author);
            
            char *y = strstr(body, "\"year\":");
            if(y) sscanf(y + 7, "%d", &year);
            
            char *i = strstr(body, "\"isbn\":\"");
            if(i) sscanf(i + 8, "%[^\"]", isbn);
            
            char *tc = strstr(body, "\"totalCopies\":");
            if(tc) sscanf(tc + 14, "%d", &total);

            addBookLogic(id, title, author, year, isbn, total);
            send_response(client_socket, cors_header, "{\"status\":\"success\"}");
        }
    }
    else if (strcmp(method, "POST") == 0 && strncmp(path, "/delete", 7) == 0) {
        // Expecting /delete?id=123
        int id;
        if (sscanf(path, "/delete?id=%d", &id) == 1) {
            deleteBookLogic(id);
            send_response(client_socket, cors_header, "{\"status\":\"deleted\"}");
        } else {
             send_response(client_socket, cors_header, "{\"status\":\"error\"}");
        }
    }
    else if (strcmp(method, "POST") == 0 && strncmp(path, "/issue", 6) == 0) {
        int id;
        if (sscanf(path, "/issue?id=%d", &id) == 1) {
            int res = issueBookLogic(id);
            if (res == 0) send_response(client_socket, cors_header, "{\"status\":\"issued\"}");
            else send_response(client_socket, cors_header, "{\"status\":\"error\"}");
        }
    }
    else if (strcmp(method, "POST") == 0 && strncmp(path, "/return", 7) == 0) {
        int id;
        if (sscanf(path, "/return?id=%d", &id) == 1) {
            int res = returnBookLogic(id);
            if (res == 0) send_response(client_socket, cors_header, "{\"status\":\"returned\"}");
            else send_response(client_socket, cors_header, "{\"status\":\"error\"}");
        }
    }
    else {
        // Serve index.html for root
        if (strcmp(path, "/") == 0 || strcmp(path, "/index.html") == 0) {
            FILE *f = fopen("index.html", "rb");
            if (f) {
                fseek(f, 0, SEEK_END);
                long fsize = ftell(f);
                fseek(f, 0, SEEK_SET);
                
                char *html = malloc(fsize + 1);
                fread(html, 1, fsize, f);
                fclose(f);
                html[fsize] = 0;
                
                char header[200];
                sprintf(header, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %ld\r\n\r\n", fsize);
                send(client_socket, header, strlen(header), 0);
                send(client_socket, html, fsize, 0);
                free(html);
            } else {
                send_response(client_socket, "HTTP/1.1 404 Not Found\r\nContent-Type: text/plain\r\n", "File not found");
            }
        } else {
             send_response(client_socket, "HTTP/1.1 404 Not Found\r\nContent-Type: text/plain\r\n", "Not Found");
        }
    }
}

int main() {
    WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(client_addr);

    // Init Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Failed. Error Code : %d", WSAGetLastError());
        return 1;
    }

    // Create Socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Could not create socket : %d", WSAGetLastError());
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Bind failed with error code : %d", WSAGetLastError());
        return 1;
    }

    // Listen
    listen(server_socket, 3);

    printf("Server started on port %d...\n", PORT);
    printf("Open http://localhost:%d in your browser\n", PORT);

    loadBooks(); // Load data

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket == INVALID_SOCKET) {
            printf("accept failed with error code : %d", WSAGetLastError());
            continue;
        }

        handle_request(client_socket);
        closesocket(client_socket);
    }

    closesocket(server_socket);
    WSACleanup();
    return 0;
}
