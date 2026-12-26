#pragma once

#include <Windows.h>
#include <Psapi.h>

#include <string>
#include <vector>
#include <map>

class KAntiCheat {
private:
	char m_Data[32];
	DWORD m_LastSend, m_PrevSend;
public:
	static KAntiCheat* GetInstance() {
		static KAntiCheat* instance = NULL;
		if (instance == NULL) {
			instance = new KAntiCheat();
		}
		return instance;
	}

	KAntiCheat() {
		m_LastSend = -1;
		memset(m_Data, 0, sizeof(m_Data));
	}

	DWORD CRC32(BYTE* buf, INT len) {
		DWORD crc = 0xFFFFFFFF;
		for (int i = 0; i < len; i++) {
			crc = crc ^ buf[i];
			for (int j = 0; j < 8; j++) {
				if (crc & 1)
					crc = (crc >> 1) ^ 0xEDB88320;
				else
					crc >>= 1;
			}
		}
		return ~crc;
	}


	void Run() {
		integrityCheck();
		m_LastSend = GetTickCount();
	}

	char* GetData() {
		return m_Data;
	}
	DWORD GetLastSend()
	{
		return m_LastSend;
	}
private:
	void integrityCheck() {
		HMODULE hModule = GetModuleHandleA(0);
		MODULEINFO modInfo;
		if (!GetModuleInformation(GetCurrentProcess(), hModule, &modInfo, sizeof(modInfo))) {
			return;
		}

		const BYTE* baseAddress = reinterpret_cast<const BYTE*>(modInfo.lpBaseOfDll);
		const IMAGE_DOS_HEADER* dosHeader = reinterpret_cast<const IMAGE_DOS_HEADER*>(baseAddress);
		if (dosHeader->e_magic != IMAGE_DOS_SIGNATURE) {
			return;
		}

		const IMAGE_NT_HEADERS* ntHeaders = reinterpret_cast<const IMAGE_NT_HEADERS*>(baseAddress + dosHeader->e_lfanew);
		if (ntHeaders->Signature != IMAGE_NT_SIGNATURE) {
			return;
		}

		PIMAGE_SECTION_HEADER sectionHeader = IMAGE_FIRST_SECTION(ntHeaders);
		for (WORD i = 0; i < ntHeaders->FileHeader.NumberOfSections; ++i) {
			std::string sectionName(reinterpret_cast<const char*>(sectionHeader[i].Name));
			if (sectionName == ".text") {
				DWORD crc = CRC32((BYTE*)(baseAddress + sectionHeader[i].VirtualAddress), sectionHeader[i].Misc.VirtualSize);
				*(DWORD*)(&m_Data[0]) = crc ^ 0xcafebabe;
				break;
			}
		}
	}
};


#include <MMSystem.h>
#include "ccddaabb.h"

#pragma warning( disable : 4800 4172 4018 )

template <class type>
struct KEncrypt
{
	enum { MAX_MEM_POOL = 12, MAX_ENCRYPT = 8, DEFAULT_ENCRYPT = 4 };

	unsigned short  m_MemPoolPos;
	unsigned short  m_ValueSize;
	char            m_EncryptSeed;
	ccddaabb        m_RC5;
	char            m_MemPool[MAX_MEM_POOL];
	char            m_TempMem[MAX_ENCRYPT];

	void  DecryptValueToPool2(char* value)
	{
		for (int i = 0; i < m_ValueSize; i++)
		{
			value[i] = m_MemPool[m_MemPoolPos + i] ^ 0xF1 ^ m_EncryptSeed;
		}
	}

	void   EncryptValueToPool2(const char* value)
	{
		for (int i = 0; i < m_ValueSize; i++)
		{
			m_MemPool[m_MemPoolPos + i] = value[i] ^ 0xF1 ^ m_EncryptSeed;
		}
	}

	void EncryptValueToPool(const char* value)
	{
		m_RC5.EncryptByte(value, m_MemPool, max(m_ValueSize, DEFAULT_ENCRYPT));

	}

	void Init()
	{
		DWORD pid = GetCurrentProcessId();
		DWORD tick = timeGetTime();
		m_ValueSize = sizeof(type);
		m_MemPoolPos = (unsigned short)(rand() + pid + tick) % (MAX_MEM_POOL - m_ValueSize);
		m_EncryptSeed = (char)(rand() + pid + tick) % 256;

		for (int i = 0; i < MAX_MEM_POOL; i++)
			m_MemPool[i] = (char)(rand() + pid + tick) % 256;

		m_RC5.Setup(NULL, pid, tick);
	}

	KEncrypt()
	{
		Init();
	}

	KEncrypt(const type& inValue)
	{
		Init();
		*this = inValue;
	}

	KEncrypt(const KEncrypt<type>& inValue)
	{
		Init();
		*this = inValue;
	}

	~KEncrypt()
	{
	}

	operator type()
	{
		type value;
		DecryptValueToPool(&value);
		return value;
	}

	operator type() const
	{
		type value;
		KEncrypt<type>* pThis = const_cast<KEncrypt<type>*>(this);
		pThis->DecryptValueToPool(&value);
		return value;
	}

	// String

	KEncrypt(const char* inValue)
	{
		Init();
		SetValue(inValue);
	}

	void SetValue(const char* inValue)
	{
		size_t len = strlen(inValue);
		if (len + 1 > MAX_MEM_POOL) {
			return;
		}
		m_ValueSize = static_cast<unsigned short>(len + 1);
		EncryptValueToPool2(inValue);
	}

	void GetValue(char* outValue, size_t maxLen) const
	{
		if (maxLen < m_ValueSize) {
			return;
		}
		KEncrypt<type>* pThis = const_cast<KEncrypt<type>*>(this);
		pThis->DecryptValueToPool2(outValue);
		outValue[m_ValueSize - 1] = '\0';
	}

	KEncrypt<type>& operator=(const char* inValue)
	{
		SetValue(inValue);
		return *this;
	}

	type operator++()
	{
		type value;
		DecryptValueToPool(&value);
		++value;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator--()
	{
		type value;
		DecryptValueToPool(&value);
		--value;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator++(int)
	{
		type value;
		DecryptValueToPool(&value);
		++value;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator--(int)
	{
		type value;
		DecryptValueToPool(&value);
		--value;
		EncryptValueToPool((char*)&value);
		return value;
	}

	void  DecryptValueToPool(bool* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 4);
		*value = *((bool*)m_TempMem);
	}

	bool operator=(bool inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const bool& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator!=(const bool& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	type operator=(char inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const char& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(BYTE* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 4);
		*value = *((BYTE*)m_TempMem);
	}

	type operator=(BYTE inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const BYTE& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(WORD* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 4);
		*value = *((WORD*)m_TempMem);
	}

	type operator=(WORD inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const WORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(int* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 4);
		*value = *((int*)m_TempMem);
	}

	type operator=(int inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(long* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 4);
		*value = *((long*)m_TempMem);
	}

	type operator=(long inValue)
	{

		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const long& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(DWORD* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 4);
		*value = *((DWORD*)m_TempMem);
	}

	type operator=(DWORD inValue)
	{

		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const DWORD& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const DWORD& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const DWORD& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const DWORD& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	type operator=(unsigned int inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const unsigned int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const unsigned int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const unsigned int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const unsigned int& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}
	bool operator<=(const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}
	bool operator>=(const unsigned int& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(float* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 4);
		*value = *((float*)m_TempMem);
	}

	type operator=(float inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const float& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(double* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 8);
		*value = *((double*)m_TempMem);
	}

	type operator=(double inValue)
	{
		type value = (type)inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}
	bool operator!=(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}
	bool operator> (const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}
	bool operator<=(const double& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}
	bool operator>=(const double& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	void  DecryptValueToPool(__int64* value)
	{
		m_RC5.DecryptByte(m_MemPool, m_TempMem, 8);
		*value = *((__int64*)m_TempMem);
	}

	type operator=(__int64 inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type operator-(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value - inValue;
	}

	type operator+(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value + inValue;
	}

	type operator*(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value * inValue;
	}

	type operator/(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return value / inValue;
	}

	type operator%(const __int64& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return value % inValue;
	}

	type& operator+= (const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value += inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator-= (const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value -= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator*= (const __int64& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value *= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator/= (const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		value /= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	type& operator%= (const __int64& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		value %= inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator==(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value == inValue);
	}

	bool operator< (const __int64& inValue)
	{

		type value;
		DecryptValueToPool(&value);
		return (value < inValue);
	}

	bool operator!=(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value != inValue);
	}

	bool operator> (const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value > inValue);
	}

	bool operator<=(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value <= inValue);
	}

	bool operator>=(const __int64& inValue)
	{
		type value;
		DecryptValueToPool(&value);
		return (value >= inValue);
	}

	bool operator=(KEncrypt<bool>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<BYTE>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<char>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<WORD>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<long>& inValue)
	{

		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<int>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<unsigned int>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<DWORD>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<float>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<double>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}

	bool operator=(KEncrypt<__int64>& inValue)
	{
		type value = inValue;
		EncryptValueToPool((char*)&value);
		return value;
	}
};

#pragma warning( default : 4800 4172 4018 )