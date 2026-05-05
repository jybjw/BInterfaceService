// 20010-09-29
// XSockAddr.h
// 
// Sock地址类

#pragma once

#ifndef X_SOCK_ADDR_H_
#define X_SOCK_ADDR_H_

#include "XDefine.h"
#include "XCritical.h"

namespace xbase {

class XBASE_API XSockAddr
{
public:
	static const XSockAddr AnyAddr;
	XSockAddr(void);
	XSockAddr(const XSockAddr& addr); 
	XSockAddr(const sockaddr_in& addr);
	XSockAddr(const string& addr); // addr such as "192.168.4.12:80" or "www.sina.com.cn:80"
	XSockAddr(const string& host, uint16 port); // host such as "192.168.4.12" or "www.sina.com.cn"
	XSockAddr(uint32 ip, uint16 port); // ip必须是网络字节序
	~XSockAddr(void);

	XSockAddr& operator = (const XSockAddr& addr);
	XSockAddr& operator = (const sockaddr_in& addr);
	XSockAddr& operator = (const sockaddr& addr);
	operator const sockaddr_in *() const;
	operator const sockaddr *() const;
	operator sockaddr_in() const;
	operator sockaddr() const;

	void   SetPort(uint16 port);
	void   SetIPAddr(uint32 ip); // ip必须是网络字节序
	BOOL   SetHost(const string& host); // host such as "192.168.4.12" or "www.sina.com.cn"
	uint16 GetPort() const;
	uint32 GetIPAddr() const;
	uint32 GetNetIPAddr() const;
	string GetHostName() const;
	string GetHostAddr() const;
	void   Reset();
	string ToString() const;

	static BOOL IsValidIP(const string& ip);
	static BOOL IsLanIP(const string& ip);
	static BOOL IsAny(const XSockAddr& addr);
	static BOOL IsLoopBack(const XSockAddr& addr);
	static BOOL IsMulticast(const XSockAddr& addr);
	static XSockAddr LocalAddr();
	static void LocalAddr(vector<string>& ips);

	friend XBASE_API bool operator <  (const XSockAddr& addr1, const XSockAddr& addr2);
	friend XBASE_API bool operator == (const XSockAddr& addr1, const XSockAddr& addr2);
	friend XBASE_API bool operator != (const XSockAddr& addr1, const XSockAddr& addr2);

private:
	sockaddr_in			m_inaddr;
	static XCritical	m_lock;
};

}//namespace xbase

using namespace xbase;

#endif//X_SOCK_ADDR_H_
