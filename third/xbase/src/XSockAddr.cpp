// 20010-09-29
// XSockAddr.h
// 
// Sock地址类

#include "XSockAddr.h"
#include "XStrUtil.h"


namespace xbase {

const XSockAddr XSockAddr::AnyAddr;
XCritical XSockAddr::m_lock;

XSockAddr::XSockAddr(void)
{
	Reset();
}

XSockAddr::XSockAddr(const XSockAddr& addr)
{
	memcpy(this, &addr, sizeof(addr));
}

XSockAddr::XSockAddr(const sockaddr_in& addr)
{
	Reset();
	m_inaddr.sin_addr.s_addr = addr.sin_addr.s_addr;
	m_inaddr.sin_port = addr.sin_port;
}

XSockAddr::XSockAddr(const string& addr)
{
	Reset();

	string host = addr;
	string port;
	size_t pos = addr.find(':');
	if (pos != string::npos)
	{
		host = addr.substr(0, addr.find(':'));
		port = addr.substr(addr.find(':') + 1);
	}
	
	SetHost(host);
	SetPort(XStrUtil::ToUIntDefault(port, 0));
}

XSockAddr::XSockAddr(const string& host, uint16 port)
{
	Reset();
	SetHost(host);
	SetPort(port);
}

XSockAddr::XSockAddr(uint32 ip, uint16 port)
{
	Reset();
	SetIPAddr(ip);
	SetPort(port);
}

XSockAddr::~XSockAddr(void)
{
	// empty
}

XSockAddr& XSockAddr::operator = (const XSockAddr& addr)
{
	if (this != &addr)
	{
		memcpy(&m_inaddr, &addr.m_inaddr, sizeof(m_inaddr));
	}
	return *this;
}

XSockAddr& XSockAddr::operator = (const sockaddr_in& addr)
{
	m_inaddr.sin_addr.s_addr = addr.sin_addr.s_addr;
	m_inaddr.sin_port = addr.sin_port;
	return *this;
}

XSockAddr& XSockAddr::operator = (const sockaddr& addr)
{
	const sockaddr_in& inaddr = (const sockaddr_in&)addr;
	m_inaddr.sin_addr.s_addr = inaddr.sin_addr.s_addr;
	m_inaddr.sin_port = inaddr.sin_port;
	return *this;
}

XSockAddr::operator const sockaddr_in *() const
{
	return &m_inaddr;
}

XSockAddr::operator const sockaddr *() const
{
	return (const sockaddr *)&m_inaddr;
}

XSockAddr::operator sockaddr_in() const
{
	return m_inaddr;
}

XSockAddr::operator sockaddr() const
{
	return *(sockaddr *)&m_inaddr;
}

void XSockAddr::SetPort(uint16 port)
{
	m_inaddr.sin_port = ntohs(port);
	return;
}

void XSockAddr::SetIPAddr(uint32 ip)
{
	m_inaddr.sin_addr.s_addr = ip;
	return;
}

BOOL XSockAddr::SetHost(const string& host)
{
	if (host.empty())
	{
		// ip set "0.0.0.0"
		m_inaddr.sin_addr.s_addr = INADDR_ANY;
		return TRUE;
	}

	XLockGuard<XCritical> lock(m_lock); // 保证多线程安全

	struct hostent *pHost = gethostbyname(host.c_str());
	if (pHost && pHost->h_addr)
	{
		m_inaddr.sin_addr = *(in_addr *)pHost->h_addr;
		return TRUE;
	}
	else
	{
		m_inaddr.sin_addr.s_addr = INADDR_NONE;
		return FALSE;
	}
}

uint16 XSockAddr::GetPort() const
{
	return ntohs(m_inaddr.sin_port);
}

uint32 XSockAddr::GetIPAddr() const
{
	return ntohl(m_inaddr.sin_addr.s_addr);
}

uint32 XSockAddr::GetNetIPAddr() const
{
	return m_inaddr.sin_addr.s_addr;
}

string XSockAddr::GetHostName() const
{
	XLockGuard<XCritical> lock(m_lock); // 保证多线程安全

	struct hostent *pHost = NULL;
	if (this->m_inaddr.sin_addr.s_addr == INADDR_ANY)
	{
		pHost = gethostbyname("");
	}
	else
	{
		pHost = gethostbyaddr((char *)&m_inaddr.sin_addr, 4, AF_INET);
	}
	if (pHost)
	{
		return pHost->h_name;
	}
	else
	{
		return "<unknown>";
	}
}

string XSockAddr::GetHostAddr() const
{
	XLockGuard<XCritical> lock(m_lock); // 保证多线程安全

	return inet_ntoa(m_inaddr.sin_addr);
}

string XSockAddr::ToString() const
{
	char buf[32];
	sprintf(buf, "%s:%d", inet_ntoa(m_inaddr.sin_addr), ntohs(m_inaddr.sin_port));
	return buf;
}

void XSockAddr::Reset()
{
	memset(&m_inaddr, 0, sizeof(m_inaddr));
	m_inaddr.sin_family = AF_INET;
	return;
}

BOOL XSockAddr::IsValidIP(const string& ip)
{
	if(ip.empty())
		return FALSE;
	uint32 a, b, c, d;
	if (4 != sscanf(ip.c_str(), "%u.%u.%u.%u", &a, &b, &c, &d))
	{
		return FALSE;
	}
	if (a > 255 || b > 255 || c > 255 || d > 255)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL XSockAddr::IsLanIP(const string& ip)
{
	if(ip.empty())
		return FALSE;
	uint32 a, b, c, d;
	if (4 != sscanf(ip.c_str(), "%u.%u.%u.%u", &a, &b, &c, &d))
	{
		return FALSE;
	}
	if (a > 255 || b > 255 || c > 255 || d > 255)
	{
		return FALSE;
	}

	if(a == 192 && b == 168)
		return TRUE;
	else if(a == 172 && (b >= 16  && b <= 31))
		return TRUE;
	else if(a == 10)
		return TRUE;

	return FALSE;
}


BOOL XSockAddr::IsAny(const XSockAddr& addr)
{
	return (addr.m_inaddr.sin_addr.s_addr == INADDR_ANY);
}

BOOL XSockAddr::IsLoopBack(const XSockAddr& addr)
{
	 return ((addr.GetIPAddr() & 0XFF000000) == 0X7f000000);
}

BOOL XSockAddr::IsMulticast(const XSockAddr& addr)
{
	uint32 ip = addr.GetIPAddr();
	return ip >= 0xE0000000 &&  // 224.0.0.0
		   ip <= 0xEFFFFFFF; // 239.255.255.255
}

XSockAddr XSockAddr::LocalAddr()
{
	XLockGuard<XCritical> lock(m_lock); // 保证多线程安全

	XSockAddr addr;
	struct hostent *pHost = gethostbyname("");
	if (pHost && pHost->h_addr)
	{
		addr.m_inaddr.sin_addr = *(in_addr *)pHost->h_addr;
	}
	return addr;
}

void XSockAddr::LocalAddr(vector<string>& ips)
{
	XLockGuard<XCritical> lock(m_lock); // 保证多线程安全

	ips.clear();
	XSockAddr addr;
	struct hostent *pHost = gethostbyname("");
	if (pHost)
	{
		for (char** pptr=pHost->h_addr_list; *pptr != NULL; ++pptr)
		{
			printf("Local addr is:%s\n", inet_ntoa(*((in_addr *)*pptr)));
			ips.push_back(inet_ntoa(*((in_addr *)*pptr)));
		}
	}
	return;
}

bool operator < (const XSockAddr& addr1, const XSockAddr& addr2)
{
	if ((addr1.GetIPAddr() < addr2.GetIPAddr()) ||
		((addr1.GetIPAddr() == addr2.GetIPAddr()) &&
		(addr1.GetPort() < addr2.GetPort())))
		return true;
	else
		return false;
}

bool operator == (const XSockAddr& addr1, const XSockAddr& addr2)
{
	if ((addr1.GetIPAddr() == addr2.GetIPAddr()) && 
		(addr1.GetPort() == addr2.GetPort()))
		return true;
	else
		return false;
}

bool operator != (const XSockAddr& addr1, const XSockAddr& addr2)
{
	if ((addr1.GetIPAddr() != addr2.GetIPAddr()) ||
		(addr1.GetPort() != addr2.GetPort()))
		return true;
	else
		return false;
}

}//namespace xbase
