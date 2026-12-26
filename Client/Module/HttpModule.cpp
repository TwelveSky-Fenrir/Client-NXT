#include "TwelveSky2Module.h"
#include "Lib/http-client-c/src/http-client-c.h"

static char http_response_text[10240] = { 0 };
static char cus_header[10240];
const char* user_agent = "User-Agent:TS2DGuardAgent\r\n";


#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>

extern "C" {

	void free_response(http_response* res)
	{
		free(res->request_uri);
		free(res->body);
		free(res->status_code);
		free(res->status_text);
		free(res->request_headers);
		free(res->response_headers);
		free(res);
	}

	void create_header(const char* custom_headers)
	{
		cus_header[0] = '\0';
		strcat(cus_header, user_agent);
		if (custom_headers != NULL) {
			strcat(cus_header, custom_headers);
			strcat(cus_header, "\r\n");
		}

	}

	char* md_http_get(char* url, const char* custom_headers)
	{
		http_response_text[0] = '\0';
		
		create_header(custom_headers);
		
		
		http_response* res = http_get(url, cus_header);
		
		if (res)
		{
			int http_ok = 0;
			int http_index = str_index_of(res->response_headers, "HTTP/");
			if (http_index >= 0)
				http_ok = http_index;
		
			/// \"headers\": \"%s\", 
			//, & res->response_headers[http_ok]
		
			sprintf( http_response_text, "status:%d\r\nbody:%s\r\nheaders:%s"
				, res->status_code_int
				, res->body
				, &res->response_headers[http_ok]
			);
		
			free_response(res);
		}
		
		return http_response_text;
	}

	char* md_http_get2(const char* port, const char* url, const char* queryParams)
	{
		http_response_text[0] = '\0';

		struct addrinfo* result = NULL;
		struct addrinfo hints;

		ZeroMemory(&hints, sizeof(hints));
		hints.ai_family = AF_UNSPEC;
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_protocol = IPPROTO_TCP;

		if (getaddrinfo(url, port, &hints, &result) != 0) {
			printf("Failed to get address info.\n");
			WSACleanup();
			return http_response_text;
		}

		SOCKET clientSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
		if (clientSocket == INVALID_SOCKET) {
			printf("Failed to create socket.\n");
			freeaddrinfo(result);
			WSACleanup();
			return http_response_text;
		}

		if (connect(clientSocket, result->ai_addr, (int)result->ai_addrlen) == SOCKET_ERROR) {
			printf("Failed to connect to server.\n");
			closesocket(clientSocket);
			freeaddrinfo(result);
			WSACleanup();
			return http_response_text;
		}

		#define MAX_BUFFER_SIZE 4096
		char request[MAX_BUFFER_SIZE];
		sprintf(request, "GET %sHTTP/1.1\r\nHost: %s\r\n\r\n", queryParams, url);
		printf(request);

		if (send(clientSocket, request, (int)strlen(request), 0) == SOCKET_ERROR) {
			printf("Failed to send request.\n");
			closesocket(clientSocket);
			freeaddrinfo(result);
			return http_response_text;
		}

		char response[MAX_BUFFER_SIZE];
		int bytesRead;
		strcat(http_response_text, "headers:");
		while ( true ) {
			bytesRead = recv(clientSocket, response, sizeof(response) - 1, 0);
			if (bytesRead < 1) break;
			response[bytesRead] = '\0';
			//printf("%s", response);
			strcat(http_response_text, response);
			break;
		}

		//printf("%s", http_response_text);

		closesocket(clientSocket);
		freeaddrinfo(result);
		WSACleanup();

		return http_response_text;
	}

	char* md_http_post(char* url, char* post_data)
	{
		http_response_text[0] = '\0';

		create_header(NULL);

		http_response* res = http_post(url, cus_header, post_data);
		if (res)
		{



			free_response(res);
		}

		return http_response_text;
	}

}
