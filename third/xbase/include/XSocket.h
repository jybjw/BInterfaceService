// 2008-12-03
// XSocket.h
// 
// socket¼òµ¥·â×°

#pragma once

#ifndef _X_SOCKET_H_
#define _X_SOCKET_H_

#ifdef WIN32
    #include <WinSock2.h>
	#include <Ws2tcpip.h>
#endif


#include "XDefine.h"
#include "XNoncopyable.h"
#include "XSockAddr.h"

namespace xbase {

////////////////////////////////////////////////////////////////////////////////
// XSocket
////////////////////////////////////////////////////////////////////////////////
class XBASE_API XSocket : XNonCopyable
{
public:
	/// constructor and destructor
	XSocket();
	XSocket(SOCKET sock);
	~XSocket();

public:
	/// attribute interfaces
	operator SOCKET();
	SOCKET GetHandle();
	void Attach(SOCKET sock);
	SOCKET Detach();
	
public:
	/// base interfaces
	BOOL Open(int ip_type = AF_INET, int stream_type = SOCK_STREAM);
	BOOL Bind(const XSockAddr& addr);
	BOOL Listen(const string& ip, int port, int backlog = -1);
	BOOL Listen(const XSockAddr& addr, int backlog = -1);
	BOOL Connect(const XSockAddr& addr);
	BOOL Connect(const string& szIP, int port);
	BOOL Accept(XSocket &sock);
	BOOL Close();
	int  GetIPType() { return m_ip_type; }
	BOOL GetLocalAddr(XSockAddr& addr);
	BOOL GetRemoteAddr(XSockAddr& addr);
	std::string   GetRemoteIP();
	int           GetRemotePort();
	std::string   GetLocalIP();
	int           GetLocalPort();

public:
	/// option interfaces
	BOOL SetReuseAddr(BOOL bl = TRUE);
	BOOL SetKeepAlive(BOOL bl = TRUE);
	BOOL SetNonBlock(BOOL bl = TRUE);
	BOOL SetNoDelay(BOOL bl = TRUE);
	BOOL SetLinger(uint16 delay/*seconds*/ = 0, BOOL bl = TRUE);
	BOOL SetSendBufSize(uint32 nSize = 8192);
	BOOL GetSendBufSize(uint32& nSize);
	BOOL SetRecvBufSize(uint32 nSize = 8192);
	BOOL GetRecvBufSize(uint32& nSize);
	void SetSendTimeout(int nSecond);
	void SetRecvTimeout(int nSecond);

public:
	
	// return >=0: send/recv number of bytes, -1: error or peer host closed
	int Send(const void* buf, int len);
	int Recv(void* buf, int len);
	int SendTo(const void* buf, int len, const XSockAddr& addr);
	int RecvFrom(void* buf, int len, XSockAddr& addr);
	int SendN(const void* buf, int len, int timeout/*millisecond*/ = -1);
	int RecvN(void* buf, int len, int timeout/*millisecond*/ = -1);
	
	/// date interfaces
	// return -1: error, 0: timeout, 1: success
	int CheckCanRecv(int timeout/*millisecond*/ = -1);
	int CheckCanSend(int timeout/*millisecond*/ = -1);


	// return -2: again, -1: error, 0: timeout, 1: success
	int _CheckCanRecv(timeval *pcTimeout = NULL);

private:
	int _CheckCanSend(timeval *pcTimeout = NULL);
	BOOL _IsSocketCanRestore();
	BOOL _CloseSocket();
	BOOL _IsSocketWouldBlock();

private:
	int             m_ip_type;
	int             m_stream_type;
	SOCKET			m_sock;

public:
	SOCKET GetSocket()
	{
		return m_sock;
	}
};

string GetPeerIPFromSocket(int sockfd);


} // namespace xbase

using namespace xbase;

#endif//_X_SOCKET_H_
