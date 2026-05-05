// 2008-12-03
// XSocket.cpp
// 
// socket简单封装

#include "XSocket.h"

namespace xbase {

#ifdef __WINDOWS__
class XWinSockInit
{
public:
	static XWinSockInit *Instance()
	{
		static XWinSockInit instance;
		return &instance;
	}

private:
	XWinSockInit()
	{
		WORD    wVersionRequested = MAKEWORD(2, 2);
		WSADATA wsaData;
		int     nRetCode = 0;
		nRetCode = WSAStartup(wVersionRequested, &wsaData);
		ASSERT((!nRetCode) && "WSAStartup failed!");
	}

	~XWinSockInit()
	{
		WSACleanup();
	}	
};

static XWinSockInit *g_pSocketInstance = XWinSockInit::Instance();
#endif//__WINDOWS__


///////////////////////////////////////////////////////////////////////
// // constructor and destructor
///////////////////////////////////////////////////////////////////////
XSocket::XSocket()
	: m_sock(INVALID_SOCKET)
{
	m_ip_type = AF_INET;
	m_stream_type = SOCK_STREAM;
	// empty
}

XSocket::XSocket(SOCKET sock)
	: m_sock(sock)
{
	// empty
}

XSocket::~XSocket()
{
	Close();
}

///////////////////////////////////////////////////////////////////////
// // attribute interfaces
///////////////////////////////////////////////////////////////////////
XSocket::operator SOCKET()
{
	return m_sock;
}

SOCKET XSocket::GetHandle()
{
	return m_sock;
}

void XSocket::Attach(SOCKET sock)
{
	if (m_sock != sock)
	{
		Close();
		m_sock = sock;
	}
}

SOCKET XSocket::Detach()
{
	SOCKET sock = m_sock;
	m_sock = INVALID_SOCKET;
	return sock;
}

///////////////////////////////////////////////////////////////////////
// // base interfaces
///////////////////////////////////////////////////////////////////////
BOOL XSocket::Open(int ip_type, int stream_type)
{ 
	Close();
	m_ip_type = ip_type;
	m_stream_type = stream_type;
	return (BOOL)(INVALID_SOCKET != (m_sock = socket(ip_type, stream_type, 0)));
}

BOOL XSocket::Bind(const XSockAddr& addr)
{
	if (m_sock == INVALID_SOCKET) return FALSE;

	return (BOOL)(0 == ::bind(m_sock, addr, sizeof(sockaddr)));
}


BOOL XSocket::Connect(const XSockAddr& addr)
{
	if (m_sock == INVALID_SOCKET) return FALSE;

	do
	{
		int ret = connect(m_sock, addr, sizeof(sockaddr));
		if (ret == 0)
		{
			return TRUE;
		}
		else if (_IsSocketCanRestore())
		{
			continue;
		}
	} while (false);

#ifdef __WINDOWS__
	if (WSAEINPROGRESS == GetLastError() || 
		WSAEALREADY == GetLastError() || 
		WSAEWOULDBLOCK == WSAGetLastError())
	{
		return TRUE;
	}
#endif//__WINDOWS__
#ifdef __GNUC__
	if (errno == EINPROGRESS || errno == EALREADY)
	{
		return TRUE;
	}
#endif//__GNUC__

	return FALSE;
}


BOOL XSocket::Connect(const string& szIP, int port)
{
	if (m_sock == INVALID_SOCKET) return FALSE;
	
	if (m_ip_type == AF_INET)
	{
		XSockAddr addr(szIP, port);
		return Connect(addr);
	}
	
//处理ipv6
	char cport[16] = {0};
	sprintf(cport, "%d", port);

	struct addrinfo hints,*res=NULL;
	memset(&hints,0,sizeof(hints));

	//hints.ai_family=AF_UNSPEC;
	hints.ai_family=AF_INET6;
	hints.ai_socktype=m_stream_type;

	hints.ai_protocol=IPPROTO_TCP;

	int rc=getaddrinfo(szIP.c_str(),  (const char*)cport, &hints, &res);

	if(rc != 0)
	{ 
		return FALSE;
	}

	rc = connect(m_sock, res->ai_addr, res->ai_addrlen);
	if(rc == SOCKET_ERROR)
	{
		return FALSE;
	}

	return TRUE;
}

BOOL XSocket::Listen(const string& ip, int port, int backlog)
{
	if (m_sock == INVALID_SOCKET) return FALSE;
	if(m_ip_type == AF_INET)
	{
		XSockAddr addr(ip.c_str(), port);
		return Listen(addr, backlog);
	}

	//处理ipv6
	//inet_pton(AF_INET6, ip.c_str(), &ip6addr.sin6_addr); //inet_pton报异常 

	char cport[16] = {0};
    sprintf(cport, "%d", port);

#ifdef __WINDOWS__
	ADDRINFO Hints, *AddrInfo;
#else
	addrinfo Hints, *AddrInfo;
#endif

	memset(&Hints, 0, sizeof(Hints));
	Hints.ai_family =AF_INET6;
	Hints.ai_socktype = m_stream_type;
	//Hints.ai_flags = AI_NUMERICHOST | AI_PASSIVE;
	int retval= getaddrinfo(ip.c_str(), (const char*)cport, &Hints, &AddrInfo);
	if(retval != 0) 
		return FALSE;
	// 绑定套接字
	if(::bind(m_sock, AddrInfo->ai_addr, AddrInfo->ai_addrlen) == SOCKET_ERROR)
	{
		return FALSE;
	}
	// 侦听
	if(listen(m_sock, 5) == SOCKET_ERROR)
		return FALSE;

	return TRUE;
}

BOOL XSocket::Listen(const XSockAddr& addr, int backlog)
{
	if (backlog < 0) backlog = 0X7FFFFFFF;
	if (m_sock == INVALID_SOCKET) return FALSE;

	if (!Bind(addr)) return FALSE;
	if (0 != listen(m_sock, backlog)) return FALSE;

	return TRUE;
}


BOOL XSocket::Accept(XSocket &sock)
{
	if(m_ip_type == AF_INET)
	{
		struct sockaddr_in addr = {};
		socklen_t sockLen = sizeof(addr);
		SOCKET s = INVALID_SOCKET;

		if (m_sock == INVALID_SOCKET)
		{
			sock.Attach(s);
			return FALSE;
		}

		do
		{
			sockLen = sizeof(addr);
			s = accept(m_sock, (sockaddr *)&addr, &sockLen);
			if (s == INVALID_SOCKET)
			{
				if (_IsSocketCanRestore())
				{
					continue;
				}
				else if (_IsSocketWouldBlock())
				{
					sock.Attach(s);
					return TRUE;
				}
				else
				{
					sock.Attach(s);
					return FALSE;
				}
			}
		} while (false);

		sock.Attach(s);
		return TRUE;
	}

	
//处理ipv6
#ifdef __WINDOWS__
	SOCKADDR_STORAGE From;
    socklen_t FromLen = sizeof(From);
	SOCKET ConnSock = accept(m_sock, (LPSOCKADDR)&From, &FromLen);
#else
	struct sockaddr_in6  From;
	socklen_t FromLen = sizeof(From);
	SOCKET ConnSock = accept(m_sock, (struct sockaddr *)&From, &FromLen);
#endif

	if(ConnSock == INVALID_SOCKET)
		return FALSE;
	sock.Attach(ConnSock);	

	return TRUE;
}

BOOL XSocket::Close()
{
	return _CloseSocket();
}

BOOL XSocket::GetLocalAddr(XSockAddr& addr)
{
	addr.Reset();
 	if (m_sock == INVALID_SOCKET) return FALSE;
 	
	sockaddr saddr;
 	int namelen = sizeof(sockaddr);
 	if (0 != getsockname(m_sock, &saddr, (socklen_t *)&namelen)) return FALSE;
	addr = saddr;
	return TRUE;
}

BOOL XSocket::GetRemoteAddr(XSockAddr& addr)
{
	addr.Reset();
	if (m_sock == INVALID_SOCKET) return FALSE;

	sockaddr saddr;
	int namelen = sizeof(sockaddr);
	if (0 != getpeername(m_sock, &saddr, (socklen_t *)&namelen)) return FALSE;
	addr = saddr;
	return TRUE;
}


string XSocket::GetRemoteIP()
{
	XSockAddr addr;
	if(!GetRemoteAddr(addr))
		return "";

	return addr.GetHostAddr();
}

int  XSocket::GetRemotePort()
{
	XSockAddr addr;
	if(!GetRemoteAddr(addr))
		return 0;

	return addr.GetPort();
}

string XSocket::GetLocalIP()
{
	sockaddr saddr;
	int namelen = sizeof(sockaddr);
	if (0 == getsockname(m_sock, &saddr, (socklen_t *)&namelen)) 
	{
		XSockAddr addr;
		addr = saddr;
		return addr.GetHostAddr();
	}

	return "";
}

int XSocket::GetLocalPort()
{
	sockaddr saddr;
	int namelen = sizeof(sockaddr);
	if (0 == getsockname(m_sock, &saddr, (socklen_t *)&namelen)) 
	{
		XSockAddr addr;
		addr = saddr;
		return addr.GetPort();
	}
	
	return 0;
}
///////////////////////////////////////////////////////////////////////
// option interfaces
///////////////////////////////////////////////////////////////////////
BOOL XSocket::SetReuseAddr(BOOL bl)
{
	if (m_sock == INVALID_SOCKET) return FALSE;

	int nVal = (int)!!bl;
	int ret = setsockopt(m_sock, SOL_SOCKET, SO_REUSEADDR, (const char *)&nVal, sizeof(int));
	return (BOOL)(0 == ret);
}

BOOL XSocket::SetKeepAlive(BOOL bl)
{
	if (m_sock == INVALID_SOCKET) return FALSE;

	int nVal = (int)!!bl;
	int ret = setsockopt(m_sock, SOL_SOCKET, SO_KEEPALIVE, (const char *)&nVal, sizeof(int));
	return (BOOL)(0 == ret);
}

BOOL XSocket::SetNoDelay(BOOL bl)
{
	if (m_sock == INVALID_SOCKET) return FALSE;
/*
	int nVal = (int)!!bl;
	int ret = setsockopt(m_sock, IPPROTO_TCP, TCP_NODELAY, (const char *)&nVal, sizeof(int));
	return (BOOL)(0 == ret);
*/
    return TRUE;
}

BOOL XSocket::SetLinger(uint16 delay, BOOL bl)
{
	struct linger lingerStruct = {bl, delay};
	int ret = setsockopt(m_sock, SOL_SOCKET, SO_LINGER, (char *)&lingerStruct, sizeof(lingerStruct));
	return (BOOL)(0 == ret);
}

BOOL XSocket::SetNonBlock(BOOL bl)
{
	if (m_sock == INVALID_SOCKET) return FALSE;

#ifdef __WINDOWS__
	unsigned long ulOption = (unsigned long)!!bl;
	int ret = ioctlsocket(m_sock, FIONBIO, (unsigned long *)&ulOption);
#endif//__WINDOWS__
#ifdef __GNUC__
	int ret = 0;
	int nFlag = 0;
	if (bl)
	{
		nFlag = ::fcntl(m_sock, F_GETFL, 0);
		ret = ::fcntl(m_sock, F_SETFL, nFlag | O_NONBLOCK);
	}
	else
	{
		nFlag = ::fcntl(m_sock, F_GETFL, 0);
		nFlag &= ~O_NONBLOCK;
		ret = ::fcntl(m_sock, F_SETFL, nFlag);
	}
#endif//__GNUC__

	return (BOOL)(0 == ret);
}

BOOL XSocket::SetSendBufSize(uint32 nSize/* = 8192*/)
{
	if (m_sock == INVALID_SOCKET) return FALSE;

	int ret = setsockopt(m_sock, SOL_SOCKET, SO_SNDBUF, (const char*)&nSize, sizeof(int));
	return (BOOL)(ret == 0);
}

BOOL XSocket::GetSendBufSize(uint32& nSize)
{
	nSize = 0;
	if (m_sock == INVALID_SOCKET) return FALSE;

	socklen_t optlen = sizeof(int);
	int ret = getsockopt(m_sock, SOL_SOCKET, SO_SNDBUF, (char *)&nSize, &optlen);
	return (BOOL)(ret == 0);
}

BOOL XSocket::SetRecvBufSize(uint32 nSize/* = 8192*/)
{
	if (m_sock == INVALID_SOCKET) return FALSE;

	int ret = setsockopt(m_sock, SOL_SOCKET, SO_RCVBUF, (const char*)&nSize, sizeof(int));
	return (BOOL)(ret == 0);
}

BOOL XSocket::GetRecvBufSize(uint32& nSize)
{
	nSize = 0;
	if (m_sock == INVALID_SOCKET) return FALSE;

	socklen_t optlen = sizeof(int);
	int ret = getsockopt(m_sock, SOL_SOCKET, SO_RCVBUF, (char *)&nSize, &optlen);
	return (BOOL)(ret == 0);
}


void XSocket::SetSendTimeout( int nSecond )
{
#ifdef __WINDOWS__
	int timeout = nSecond * 1000;
	::setsockopt(m_sock, SOL_SOCKET, SO_SNDTIMEO, (char*)&timeout, sizeof(timeout));
#else
	timeval tv;
	tv.tv_sec = nSecond; 
	tv.tv_usec = 0;
	::setsockopt(m_sock, SOL_SOCKET, SO_SNDTIMEO, (char*)&tv, sizeof(tv));
#endif	
}

void XSocket::SetRecvTimeout( int nSecond )
{
#ifdef __WINDOWS__
	int timeout = nSecond * 1000;
	::setsockopt(m_sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
#else
	timeval tv;
	tv.tv_sec = nSecond;
	tv.tv_usec = 0;
	::setsockopt(m_sock, SOL_SOCKET, SO_RCVTIMEO, (char*)&tv, sizeof(tv));
#endif	
}


///////////////////////////////////////////////////////////////////////
// date interfaces
///////////////////////////////////////////////////////////////////////
int XSocket::CheckCanRecv(int timeout)
{
	int ret = 0;
	struct timeval tv = {};
	timeval *pcTimeout = NULL;

	if (m_sock == INVALID_SOCKET) return -1;

	if (timeout >= 0)
	{
		tv.tv_sec = timeout / 1000;
		tv.tv_usec = (timeout % 1000) * 1000;
		pcTimeout = &tv;
	}

	do 
	{
		ret = _CheckCanRecv(pcTimeout);
	} while (-2 == ret);
	
	return ret;
}

int XSocket::CheckCanSend(int timeout)
{
	int ret = 0;
	struct timeval tv = {};
	timeval *pcTimeout = NULL;

	if (m_sock == INVALID_SOCKET) return -1;

	if (timeout >= 0)
	{
		tv.tv_sec = timeout / 1000;
		tv.tv_usec = (timeout % 1000) * 1000;
		pcTimeout = &tv;
	}

	do 
	{
		ret = _CheckCanSend(pcTimeout);
	} while (-2 == ret);

	return ret;
}

int XSocket::Send(const void* buf, int len)
{
	if ((m_sock == INVALID_SOCKET)) return -1;
	if ((buf == NULL) || (len <= 0)) return 0;

	int ret = send(m_sock, (const char *)buf, len, 0);
	
	return ret;
}

int XSocket::SendTo(const void* buf, int len, const XSockAddr& addr)
{
	if (m_sock == INVALID_SOCKET) return -1;
	if ((buf == NULL) || (len <= 0)) return 0;

	int ret = sendto(m_sock, (const char *)buf, len, 0, addr, sizeof(sockaddr));
	if (ret <= 0 )
	{
		return -1;
	}

	return 0;
}

int XSocket::Recv(void* buf, int len)
{
	if ((m_sock == INVALID_SOCKET)) return -1;
	if ((buf == NULL) || (len <= 0)) return 0;

	int ret = recv(m_sock, (char *)buf, len, 0);

	return ret;
}

int XSocket::RecvFrom(void* buf, int len, XSockAddr& addr)
{
	sockaddr saddr;
	addr.Reset();
	if (m_sock == INVALID_SOCKET) return -1;
	if ((buf == NULL) || (len <= 0)) return 0;

	do
	{
		socklen_t fromlen = (socklen_t)sizeof(sockaddr);
		int ret = recvfrom(m_sock, (char *)buf, len, 0, &saddr, &fromlen);
		if (ret == 0) return -1; // closed by remote host
		if (ret < 0)
		{
			if (_IsSocketCanRestore())
			{
				continue;
			}
			if (_IsSocketWouldBlock())
			{
				return 0;
			}
			return -1;
		}
		addr = saddr;
		return ret;
	} while (false);

	return 0;

}

int XSocket::SendN(const void* buf, int len, int timeout)
{
	if (m_sock == INVALID_SOCKET) return -1;
	if ((buf == NULL) || len <= 0) return -1;

	int sendsize = 0;
	do
	{
		int ret = CheckCanSend(timeout);
		if (ret == -1) return -1;
		if (ret == 0) return sendsize;

		ret = Send((const char *)buf + sendsize, len - sendsize);
		if (ret < 0) return -1;
		sendsize += ret;
	} while(sendsize < len);

	ASSERT(sendsize == len);
	return sendsize;
}

int XSocket::RecvN(void* buf, int len, int timeout)
{
	if (m_sock == INVALID_SOCKET) return -1;
	if ((buf == NULL) || len <= 0) return -1;

	int recvsize = 0;
	do
	{
		int ret = CheckCanRecv(timeout);
		if (ret == -1) return -1;
		if (ret == 0) return recvsize;

		ret = Recv((char *)buf + recvsize, len - recvsize);
		if (ret < 0)
		{
			// 有可能对方发完数据马上关闭了连接,先把本次接收的数据传上去,下次调用再返回-1
			if (recvsize > 0)
				return recvsize;
			else
				return -1;
		}
		recvsize += ret;
	} while(recvsize < len);

	ASSERT(recvsize == len);
	return recvsize;
}

///////////////////////////////////////////////////////////////////////
// private interfaces
///////////////////////////////////////////////////////////////////////
int XSocket::_CheckCanRecv(timeval *pcTimeout)
{
	fd_set FDSet;
	FD_ZERO(&FDSet);
	FD_SET(m_sock, &FDSet);

	// If timeout is NULL (no timeout), select can block indefinitely.
	// In windows, pcTimeout not altered; In linux, pcTimeout may update.
	int ret = select((int)m_sock + 1, &FDSet, NULL, NULL, pcTimeout);
	if (ret == 0) return 0;
	if (ret > 0 && FD_ISSET(m_sock, &FDSet)) 
	{
		return 1;
	}	
	if (_IsSocketCanRestore()) return -2;

	return -1;
}

int XSocket::_CheckCanSend(timeval *pcTimeout)
{
	fd_set FDSet;
	FD_ZERO(&FDSet);
	FD_SET(m_sock, &FDSet);

	// If timeout is NULL (no timeout), select can block indefinitely.
	// In windows, pcTimeout not altered; In linux, pcTimeout may update.
	int ret = select((int)m_sock + 1, NULL, &FDSet, NULL, pcTimeout);
	if (ret == 0) return 0;
	if (ret > 0 && FD_ISSET(m_sock, &FDSet) ) 
	{
		return 1;
	}
	if (_IsSocketCanRestore()) return -2;

	return -1;
}

#ifdef __WINDOWS__
BOOL XSocket::_IsSocketCanRestore()
{
	return (BOOL)(WSAGetLastError() == EINTR);
}

BOOL XSocket::_IsSocketWouldBlock()
{
	return (BOOL)((WSAEWOULDBLOCK == WSAGetLastError()) ||
				  (WSA_IO_PENDING == WSAGetLastError()));
}

BOOL XSocket::_CloseSocket()
{
	BOOL bRet = TRUE;
	if (m_sock != INVALID_SOCKET)
	{
		shutdown(m_sock, SD_SEND);
		bRet = (BOOL)(0 == closesocket(m_sock));
		m_sock = INVALID_SOCKET;
	}
	return bRet;
}
#endif//__WINDOWS__

#ifdef __GNUC__
BOOL XSocket::_IsSocketCanRestore()
{
	return (BOOL)(EINTR == errno);
}

BOOL XSocket::_IsSocketWouldBlock()
{
	return (BOOL)(EAGAIN == errno || EWOULDBLOCK == errno);
}

BOOL XSocket::_CloseSocket()
{
	BOOL bRet = TRUE;
	if (m_sock != INVALID_SOCKET)
	{
		shutdown(m_sock, SHUT_WR);
		bRet = (BOOL)(0 == close(m_sock));
		m_sock = INVALID_SOCKET;
	}
	return bRet;
}

#endif//__GNUC__


string IntIP2String(int sockfd)
{
	string szRet;
	sockaddr saddr;
	int namelen = sizeof(sockaddr);
	if(sockfd != INVALID_SOCKET  && 0 == getpeername(sockfd, &saddr, (socklen_t *)&namelen))
	{
		XSockAddr xAddr;
		xAddr = saddr;
		szRet = xAddr.GetHostAddr();
	}

	return szRet;
}


} // namespace xbase
