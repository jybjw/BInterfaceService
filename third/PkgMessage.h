
#ifndef  __PKGMESSAGE__H__
#define  __PKGMESSAGE__H__
#include "XDefine.h"
#define   PKGVERSION 2000
//--------------------------------------------------------------------------

class PkgMessage
{
public:
	enum { PKGHEADLEN = 20};
	enum { VERSION = 4};
	enum { CSEQ    = 4};
	enum { LENGTH  = 4};
	enum { COMMAND = 4};
	enum { EXTEND  = 4};
	enum { MAX_BODY_LENGHT = 1024*64 - PKGHEADLEN -1};

	PkgMessage()
		: m_nBodyLen(0),
		  m_nPkgVer(PKGVERSION),
		  m_nPkgCesq(0),
		  m_nPkgLen(0),
		  m_nPkgCmd(-1),
		  m_nAlready(0)
		
	{
		memset(m_pBuff,0x00,PKGHEADLEN + MAX_BODY_LENGHT);
	}

	char* Buffer()
	{
		return m_pBuff+m_nAlready;
	}

	char* BodyBuffer()
	{
		return m_pBuff + PKGHEADLEN + m_nAlready;
	}
	
	char* PkgBuffer()
	{
		return m_pBuff + PKGHEADLEN;
	}
	
	void SetAlreadyUse(uint32 len)
	{
		m_nAlready = len;
	}

	size_t Length() const
	{
		return PKGHEADLEN + m_nPkgLen - m_nAlready;
	}

	size_t BodyLength() const
	{
		return m_nPkgLen - m_nAlready;
	}
	
	size_t HeadLength() const
	{
		return PKGHEADLEN - m_nAlready;
	}

	int GetCmd() const
	{
		return m_nPkgCmd;
	}
	//解析头获得bodylength
	bool DecodeHeader()
	{
		memcpy(&m_nPkgVer,  m_pBuff,    VERSION);
		memcpy(&m_nPkgCesq, m_pBuff+4,  CSEQ);
		memcpy(&m_nPkgLen,  m_pBuff+8,  LENGTH);
		memcpy(&m_nPkgCmd,  m_pBuff+12, COMMAND);
		if(m_nPkgVer != PKGVERSION || m_nPkgLen < 0)
		{
			return false;
		}
		return true;
	}

	int GetPackageType()
	{
		return m_nPkgCmd;
	}
		
	int GetPackageCesq()
	{
		return m_nPkgCesq;
	}

	int SetPackageCesq(int nCesq)
	{
		m_nPkgCesq = nCesq;
		return m_nPkgCesq;
	}

	void EmptyUsed()
	{
		m_nBodyLen = 0;
	}

	bool AddData(char data)
	{
		return AddData(&data, 1);
	}

	bool AddData(uint32 data)
	{
		return AddData(reinterpret_cast<const char*>(&data), sizeof(uint32));
	}

	bool AddData(const char *const pData, uint32 nSize)
	{
		if ( nSize > MAX_BODY_LENGHT + PKGHEADLEN - m_nBodyLen )
			return false;
		else
		{
			memcpy(m_pBuff + m_nBodyLen, pData, nSize);
			m_nBodyLen += nSize;
			return true;
		}
	}

	bool AddData(unsigned short data)
	{
		return AddData(reinterpret_cast<const char*>(&data), sizeof(unsigned short));
	}
	bool AddData(int data)
	{
		return AddData(reinterpret_cast<const char*>(&data),sizeof(int));
	}
	bool CreatePackage(int nCmd,char* pData, int nDataSize)
	{
		m_nPkgLen = nDataSize;
		m_nPkgCmd = nCmd;
		if(m_nPkgLen < MAX_BODY_LENGHT - 1)
		{
			EmptyUsed();
			m_nPkgLen++;            //一个结束\0长度
			AddData(PKGVERSION);
			AddData(m_nPkgCesq);
			AddData(m_nPkgLen);
			AddData(m_nPkgCmd);

			m_nBodyLen += 4;       //扩展位长度

			AddData(pData,nDataSize);
			char nullTerm = '\0';
			AddData(nullTerm);
			return true;
		}
		return false;
		
	}

	bool CreatePackage(int Type,std::string stxt)
	{
		m_nPkgLen = stxt.size();	
		m_nPkgCmd = Type;
		if(m_nPkgLen < MAX_BODY_LENGHT - 1)
		{
			EmptyUsed();

			m_nPkgLen++;//'\0'

			AddData(PKGVERSION);
			AddData(m_nPkgCesq);
			AddData(m_nPkgLen);
			AddData(m_nPkgCmd);

			m_nBodyLen += 4;   //扩展位长度

			uint32 length=stxt.size();
			AddData(stxt.c_str(),length);

			char nullTerm='\0';
			AddData(nullTerm);
			return true;
		}
		return false;
	}
private:
	char    m_pBuff[PKGHEADLEN + MAX_BODY_LENGHT];
	uint32  m_nBodyLen;
	int     m_nPkgVer;
	int     m_nPkgCesq;
	int     m_nPkgLen;
	int     m_nPkgCmd;
	uint32  m_nAlready;
};
//--------------------------------------------------------------------------
#endif