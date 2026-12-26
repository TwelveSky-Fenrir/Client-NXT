
#ifdef _USRDLL
#define MD_API __declspec(dllexport)
#else
#define MD_API __declspec(dllimport)
#endif

#ifndef HANDLE
typedef void* HANDLE;
#endif

extern "C" {

	MD_API char* md_http_get(char* url, const char* custom_headers);
	MD_API char* md_http_get2(const char* port, const char* url, const char* queryParams);
	MD_API char* md_http_post(char* url, char* post_data);
	MD_API char* md_anti_vm(void);

	MD_API void md_close_client();
	MD_API char* md_anti_multiclient(int num, int *empty);
}