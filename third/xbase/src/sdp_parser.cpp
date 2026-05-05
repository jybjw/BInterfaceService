
#include "sdp_parser.h"
#include <cstring>
#include <iostream>

using namespace std;


sdp_parser::sdp_parser(const std::string & sdp)
{
	this->sdpTxt.resize(sdp.length());
	for(unsigned int i = 0; i < sdp.length(); ++i)
	{
		this->sdpTxt[i] = sdp[i];
	}
}

sdp_parser::~sdp_parser()
{
}
/*
v=0
o=- 19172 19172 IN IP6 fe80::21f:16ff:fe28:51ee%5
s=-  
c=IN IP6 fe80::21f:16ff:fe28:51ee%5
t=0 0
a=range:npt=0-20
m=video 0 RTP/AVP 96
a=control:trackid=0
a=rtpmap:96 H264/90000
a=fmtp:96 profile-level-id=42A01E;packetization-mode=1
*/
bool sdp_parser::parser()
{
	vector<char>::size_type lineBegin = 0;
	bool procHeader = true;
	string peerAddr;
	
	while(lineBegin < this->sdpTxt.size())
	{
		if (this->sdpTxt[lineBegin] == 'v')
		{
			
		}
		else if (this->sdpTxt[lineBegin] == 'c')
		{
			//m=video 0 RTP/AVP 96
			int i = lineBegin +7;
			int endpos = i;
			if (this->sdpTxt[i] == '6')
			{
				i = i+2;
				for (  ;endpos< this->sdpTxt.size() ; endpos++ )
				{
					if ( this->sdpTxt[endpos] == '\r')
					{
						break;
					}
				}
				for ( ;i< endpos ; i++ )
				{
					m_szSdpIPStype = "IP6";
					m_szSource += this->sdpTxt[i];
				}
			}
			else
			{
				vector<string> tokens;
				get_tokens(lineBegin + 2, tokens);
				if (tokens[1] == "IP6")
				{

				}
				if (tokens.size() > 4 || tokens.size() < 3 )
				{
					printf("************sdp_parser::parser()::m=\r\n");
					return false;
				}
				if ( tokens.size() == 4 )
				{
					m_szSdpIPStype = tokens[1];
					m_szSource = tokens[2];
					m_szSeverPort = tokens[3];
				}
				if ( tokens.size() == 3 )
				{
					m_szSdpIPStype = tokens[1];
					m_szSource = tokens[2];
					m_szSeverPort = "";
				}
			}

		}
		else if (this->sdpTxt[lineBegin] == 'm')
		{
			procHeader = false;
			//m=video 0 RTP/AVP 96
			vector<string> tokens;
			get_tokens(lineBegin + 2, tokens);
			if (tokens.size() != 4)
			{
				printf("************sdp_parser::parser()::m=\r\n");
				return false;
			}
			m_szProtocolStype = tokens[2];
		}
		else if (this->sdpTxt[lineBegin] == 'a')
		{
			//a=range:npt=now-
			//a=rtpmap:0 PCMU/8000
			vector<string> tokens;
			get_tokens(lineBegin + 2, tokens);
			if (tokens.size() < 1)
			{
				printf("*************a=::tokens.size() < 1\r\n");
				return false;
			}
			if(procHeader)
			{
				//a=range:npt=now-
			}
			else
			{
				/*
				v=0
				o=- 1624008039 1624008039 IN IP4 192.168.5.231
				s=-  
				c=IN IP4 192.168.5.231
				t=0 0
				a=range:npt=0-116
				m=video 0 RTP/AVP 96
				a=control:trackid=0
				a=rtpmap:96 H264/90000
				a=fmtp:96 profile-level-id=42A01E;packetization-mode=1;sprop-parameter-sets=
				*/
				if ( tokens[0] == "")
				{
				}
				
				if (tokens[0] == "rtpmap" )
				{
					if (tokens.size() < 3)
					{
						printf("*************a=rtpmap::tokens.size() < 3\r\n");
						return false;
					}
				}
				else if (tokens[0] == "control")
				{
					if (tokens.size() < 2)
					{
						printf("*************a=control::tokens.size() < 2\r\n");
						return false;
					}
					m_szSdpControl = tokens[1];
				}
			}
		}
		
		lineBegin = next_line(lineBegin);
	}
	
	return true;
}
vector<char>::size_type sdp_parser::next_line(vector<char>::size_type curLineBegin)
{
	vector<char>::size_type n = curLineBegin;
	for( ;(n + 1) < this->sdpTxt.size(); n++)
	{
		if (this->sdpTxt[n] == '\r' && this->sdpTxt[n+1] == '\n')
			return n + 2;
	}
	return this->sdpTxt.size();
}
void sdp_parser::get_tokens(std::vector<char>::size_type tokenBegin, std::vector<std::string> & outTokens)
{
	vector<char>::size_type n = tokenBegin;
	vector<char>::size_type curTokenBegin = tokenBegin;
	string temp;
	for(; n < this->sdpTxt.size(); n++)
	{
		if( this->sdpTxt[n] == ' ' || this->sdpTxt[n] == ':' || this->sdpTxt[n] == '\r')
		{
			int len = (int)(n - curTokenBegin);
			if(len > 0)
			{
				temp.assign(&this->sdpTxt[curTokenBegin], len);
				outTokens.push_back(temp);
			}
			if (this->sdpTxt[n] == '\r' && (n + 1) < this->sdpTxt.size() && this->sdpTxt[n+1] == '\n') // end of line
				return;
			curTokenBegin = n + 1;
		}
	}
	if (n == this->sdpTxt.size())
	{
		int len = (int)(n - curTokenBegin);
		if(len > 0)
		{
			temp.assign(&this->sdpTxt[curTokenBegin], len);
			outTokens.push_back(temp);
			//cout << "find Token [" << temp << "]" << endl;
		}
	}
}
int sdp_parser::GetSdpProtocolStype()
{
	if ( m_szProtocolStype == "RTP/AVP")
	{
		return 2;
	}
	else if ( m_szProtocolStype == "RTP/AVP/TCP")
	{
		return 1;
	}
	else
	{
		return -1;
	}
}
std::string sdp_parser::GetSdpSource()
{
	std::string szTempSource;
	char * start = (char * )m_szSource.c_str();
	if ( strstr(m_szSource.c_str(),"/") ==  NULL)
	{
		return m_szSource;
	}
	else
	{
		char * end = strstr(start,"/");
		end[0] = 0;
		szTempSource = start;
		return szTempSource;
	}
}

