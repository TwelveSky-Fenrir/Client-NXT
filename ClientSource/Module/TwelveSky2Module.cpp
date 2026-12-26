#include "TwelveSky2Module.h"

/*
#include <string>
#include <vector>
#include <iostream>

#include <comdef.h>
#include <Wbemidl.h>
#include <ntddscsi.h>
#include <propvarutil.h>
#pragma comment(lib, "Propsys.lib")
#pragma comment(lib, "Wbemuuid.lib")*/
/*
std::wstring to_wstring(int val)
{
	wchar_t t[128];
	wsprintfW( t, L"%d", val );
	return std::wstring( t );
}

std::wstring to_wstring( bool val )
{
	wchar_t t[128];
	wsprintfW( t, L"%s", val ? "true" : false );
	return std::wstring( t );
}
*/

/*
// we just need this for purposes of unique machine id. So any one or two mac's is       
// fine. 
#define WIN32_LEAN_AND_MEAN

#include <intrin.h>       
#include <iphlpapi.h>     
#ifndef _MSC_VER
#include <cpuid.h>
#else
#pragma comment(lib, "iphlpapi.lib")
#endif

typedef USHORT u16;
typedef UINT u32;
u16 hashMacAddress(PIP_ADAPTER_INFO info)
{
	u16 hash = 0;
	for (u32 i = 0; i < info->AddressLength; i++)
	{
		hash += (info->Address[i] << ((i & 1) * 8));
	}
	return hash;
}

void getMacHash(u16& mac1, u16& mac2)
{
	IP_ADAPTER_INFO AdapterInfo[32];
	DWORD dwBufLen = sizeof(AdapterInfo);

	DWORD dwStatus = GetAdaptersInfo(AdapterInfo, &dwBufLen);
	if (dwStatus != ERROR_SUCCESS)
		return; // no adapters.      

	PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;
	mac1 = hashMacAddress(pAdapterInfo);
	if (pAdapterInfo->Next)
		mac2 = hashMacAddress(pAdapterInfo->Next);

	// sort the mac addresses. We don't want to invalidate     
	// both macs if they just change order.           
	if (mac1 > mac2)
	{
		u16 tmp = mac2;
		mac2 = mac1;
		mac1 = tmp;
	}
}

u16 getVolumeHash()
{
	DWORD serialNum = 0;

	// Determine if this volume uses an NTFS file system.      
	GetVolumeInformationA("c:\\", NULL, 0, &serialNum, NULL, NULL, NULL, 0);
	u16 hash = (u16)((serialNum + (serialNum >> 16)) & 0xFFFF);

	return hash;
}

u16 getCpuHash()
{
	int cpuinfo[4] = { 0, 0, 0, 0 };
	__cpuid(cpuinfo, 0);
	u16 hash = 0;
	u16* ptr = (u16*)(&cpuinfo[0]);
	for (u32 i = 0; i < 8; i++)
		hash += ptr[i];

	return hash;
}

const char* getMachineName()
{
	static char computerName[1024];
	DWORD size = 1024;
	GetComputerNameA(computerName, &size);
	return &(computerName[0]);
}
*/

/*
class HardwareId {
private:


	struct {

		std::wstring Manufacturer;
		std::wstring Product;
		std::wstring Version;
		std::wstring SerialNumber;

	} SMBIOS;
	struct {

		std::wstring ProcessorId;
		std::wstring Manufacturer;
		std::wstring Name;
		int Cores;
		int Threads;

	} CPU;

	std::wstring GetHKLM(std::wstring SubKey, std::wstring Value) {
		DWORD Size = 0;
		std::wstring Ret = L"";

		RegGetValueW(HKEY_LOCAL_MACHINE,
			SubKey.c_str(),
			Value.c_str(),
			RRF_RT_REG_SZ,
			NULL,
			NULL,
			&Size);

		Ret.resize(Size);

		RegGetValueW(HKEY_LOCAL_MACHINE,
			SubKey.c_str(),
			Value.c_str(),
			RRF_RT_REG_SZ,
			NULL,
			&Ret[0],
			&Size);

		return Ret.c_str();
	}



	template <typename T>
	void QueryWMI(std::wstring WMIClass, std::wstring Field, std::vector <T>& Value, const wchar_t* ServerName = L"ROOT\\CIMV2") {
		std::wstring Query(L"SELECT ");
		Query.append(Field.c_str()).append(L" FROM ").append(WMIClass.c_str());

		IWbemLocator* Locator = NULL;
		IWbemServices* Services = NULL;
		IEnumWbemClassObject* Enumerator = NULL;
		IWbemClassObject* ClassObject = NULL;
		VARIANT Variant = {};
		DWORD Returned = 0;


		HRESULT hResult = CoInitializeEx(NULL, COINIT_MULTITHREADED);


		if (FAILED(hResult)) {
			return;
		}


		hResult = CoInitializeSecurity(NULL,
			-1,
			NULL,
			NULL,
			RPC_C_AUTHN_LEVEL_DEFAULT,
			RPC_C_IMP_LEVEL_IMPERSONATE,
			NULL,
			EOAC_NONE,
			NULL);



		if (FAILED(hResult)) {
			CoUninitialize();
			return;
		}


		hResult = CoCreateInstance(CLSID_WbemLocator,
			NULL,
			CLSCTX_INPROC_SERVER,
			IID_IWbemLocator,
			reinterpret_cast<PVOID*>(&Locator));


		if (FAILED(hResult)) {
			CoUninitialize();
			return;
		}


		hResult = Locator->ConnectServer(_bstr_t(ServerName),
			NULL,
			NULL,
			NULL,
			NULL,
			NULL,
			NULL,
			&Services);


		if (FAILED(hResult)) {
			Locator->Release();
			CoUninitialize();
			return;
		}


		hResult = CoSetProxyBlanket(Services,
			RPC_C_AUTHN_WINNT,
			RPC_C_AUTHZ_NONE,
			NULL,
			RPC_C_AUTHN_LEVEL_CALL,
			RPC_C_IMP_LEVEL_IMPERSONATE,
			NULL,
			EOAC_NONE);


		if (FAILED(hResult)) {
			Services->Release();
			Locator->Release();
			CoUninitialize();
			return;
		}


		hResult = Services->ExecQuery(bstr_t(L"WQL"),
			bstr_t(Query.c_str()),
			WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
			NULL,
			&Enumerator);


		if (FAILED(hResult)) {
			Services->Release();
			Locator->Release();
			CoUninitialize();
			return;
		}

		while (Enumerator) {

			HRESULT Res = Enumerator->Next(WBEM_INFINITE,
				1,
				&ClassObject,
				&Returned);

			if (!Returned) {
				break;
			}

			Res = ClassObject->Get(Field.c_str(),
				0,
				&Variant,
				NULL,
				NULL);

			if (typeid(T) == typeid(long) || typeid(T) == typeid(int)) {
				Value.push_back((T)Variant.intVal);
			}
			else if (typeid(T) == typeid(bool)) {
				Value.push_back((T)Variant.boolVal);
			}
			else if (typeid(T) == typeid(unsigned int)) {
				Value.push_back((T)Variant.uintVal);
			}
			else if (typeid(T) == typeid(short)) {
				Value.push_back((T)Variant.iVal);
			}
			else if (typeid(T) == typeid(unsigned short)) {
				Value.push_back((T)Variant.uiVal);
			}
			else if (typeid(T) == typeid(long long)) {
				Value.push_back((T)Variant.llVal);
			}
			else if (typeid(T) == typeid(unsigned long long)) {
				Value.push_back((T)Variant.ullVal);
			}
			else {
				Value.push_back((T)((bstr_t)Variant.bstrVal).copy());
			}

			std::wcout << Field << ": " << Value.at( Value.size() - 1 ) << std::endl;

			VariantClear(&Variant);
			ClassObject->Release();
		}

		if (!Value.size()) {
			Value.resize(1);
		}
		else {
			
		}

		Services->Release();
		Locator->Release();
		Enumerator->Release();
		CoUninitialize();
	}

	static std::wstring SafeString(const wchar_t* pString) {
		return std::wstring((pString == NULL ? L"(null)" : pString));
	}

public:
	void QuerySMBIOS() {

		std::vector <const wchar_t*> Manufacturer;
		std::vector <const wchar_t*> Product;
		std::vector <const wchar_t*> Version;
		std::vector <const wchar_t*> SerialNumber;

		QueryWMI(L"Win32_BaseBoard", L"Manufacturer", Manufacturer);
		QueryWMI(L"Win32_BaseBoard", L"Product", Product);
		QueryWMI(L"Win32_BaseBoard", L"Version", Version);
		QueryWMI(L"Win32_BaseBoard", L"SerialNumber", SerialNumber);


		this->SMBIOS.Manufacturer = SafeString(Manufacturer.at(0));
		this->SMBIOS.Product = SafeString(Product.at(0));
		this->SMBIOS.Version = SafeString(Version.at(0));
		this->SMBIOS.SerialNumber = SafeString(SerialNumber.at(0));

	}


	void QueryProcessor() {

		std::vector <const wchar_t*> ProcessorId;
		std::vector <const wchar_t*> Manufacturer;
		std::vector <const wchar_t*> Name;
		std::vector <int> Cores;
		std::vector <int> Threads;

		QueryWMI(L"Win32_Processor", L"ProcessorId", ProcessorId);
		QueryWMI(L"Win32_Processor", L"Manufacturer", Manufacturer);
		QueryWMI(L"Win32_Processor", L"Name", Name);
		QueryWMI<int>(L"Win32_Processor", L"NumberOfCores", Cores);
		QueryWMI<int>(L"Win32_Processor", L"NumberOfLogicalProcessors", Threads);

		this->CPU.ProcessorId = SafeString(ProcessorId.at(0));
		this->CPU.Manufacturer = SafeString(Manufacturer.at(0));
		this->CPU.Name = SafeString(Name.at(0));
		this->CPU.Cores = Cores.at(0);
		this->CPU.Threads = Threads.at(0);

	}
};
*/

extern "C" {

	SAMPLEDLL_API void get()
	{
		struct WSAData WSAData;
		std::string errText = "";

		memset(&WSAData, 0, sizeof(WSAData));
		if (WSAStartup(MAKEWORD(2, 2), &WSAData) != 0)
			return;

		struct http_response* hresp = http_get("http://svlnw33.12sky2.online/api/TS2DGuard/Connect", "User-Agent:TS2DGuardAgent\r\n");
		if (!hresp)
		{
			errText = "!http_get()";
			goto err;
		}
		if ( !hresp->body )
		{
			errText = "!http_get()->body";
			goto err;
		}
		printf("header: %s\r\n",hresp->response_headers);
		printf("body: %s\r\n",hresp->body);

		
		/*int start_ip = str_index_of(hresp->body, ": ");
		int end_ip = str_index_of(hresp->body, "</body>");
		printf("\r\n: %d,%d\r\n", start_ip, end_ip);

		if (start_ip < 0 || end_ip < 0)
		{
			errText = "Could not parse your IPAddress";
			goto err;
		}
		start_ip += 2;

		char ip[16] = {0,};
		memset(ip, 0, 16);
		memcpy( ip, &hresp->body[start_ip], end_ip-start_ip );
		printf( "ip: %s\r\n", ip );*/


		return;

	err:
		MessageBoxA(NULL, errText.c_str(), "TS2DGuard", MB_OK | MB_ICONERROR);
		exit(0);
	}

    SAMPLEDLL_API int addNumbers(int a, int b)
    {
		//HardwareId hw;
		//hw.QuerySMBIOS();
		//hw.QueryProcessor();


        return a + b;
    }

}