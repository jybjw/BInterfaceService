
#include "rtsp_parser.h"
#include <iostream>
#include <cstdlib>

using namespace std;

#define MAX_TOKEN_LENGTH 64

rtsp_parser::rtsp_parser(const char * info, size_t len)
 :rtspTxt(len, 0),rtspTxtSize(len), statusCode(0),contentLength(0), payloadBeginPos(0)
{
	memcpy(&(rtspTxt[0]), info, len);
	//this->rtspTxt.assign(info.begin(), info.begin() + len);
	rtsp_scale = 0;
	sresponserange = "" ;
	transport = "";
}

rtsp_parser::~rtsp_parser()
{
	
}

std::string rtsp_parser::rtsp_requstcmd()
{
	return rtsprequstcmd;
}

std::string rtsp_parser::rtsp_seq()
{
	return requstcseq;
}

std::string rtsp_parser::rtsp_eventtype()
{
	return rtspeventtype;
}

int rtsp_parser::parser_request()
{
	vector<char>::size_type tokenBeginPos = 0;
	vector<char>::size_type tokenEndPos;

	string sDebug;
	sDebug.assign( &rtspTxt[0], rtspTxtSize);
	cout << sDebug << endl;
	for (;;)
	{
		tokenEndPos = get_token(tokenBeginPos, true);
		if (is_rtsp_requst(tokenBeginPos, tokenEndPos))
		{
			tokenBeginPos = next_line(tokenEndPos);
			continue;
		}
		else if (is_rtsp_head(tokenBeginPos, tokenEndPos))
		{
			string headName, headValue;
			token_to_string(tokenBeginPos, tokenEndPos, headName);
			tokenBeginPos = next_token(tokenEndPos);
			if (tokenBeginPos >= this->rtspTxtSize)
				return -13;
			tokenEndPos = get_token(tokenBeginPos, false);
			token_to_string(tokenBeginPos, tokenEndPos, headValue);
			if (headName == "CSeq"){
				this->requstcseq = headValue;
			}
			else if (headName == "Session" ){
				//Session: 2305275474;timeout=60
				this->sessionTxt = headValue;
			}
			else if (headName == "Event-Type"){
				this->rtspeventtype = headValue;
			}
			else if (headName == "Range")
			{
				this->srequstrange = headValue;
			}
			
			tokenBeginPos = next_line(tokenEndPos);
			if (tokenBeginPos >= this->rtspTxtSize)
				return -13;
			//cout << "find response head [" << headName << "=" << headValue << "]" << endl;
			continue;
		}
		else if(is_rtsp_headend(tokenBeginPos, tokenEndPos))
		{
			return (int)(tokenEndPos+1);
		}
		
		
	}
	return 0;
	
}

void rtsp_parser::rtsp_setupcseq(std::string & outString)
{
	outString = responsecseq;
}

bool rtsp_parser::is_rtsp_requst(size_type begin, size_type end)
{
	if( (end - begin) <= 1 )
		return false;
	const char * RTSPFLAG = "rtsp:";
	for (int i = 0; i < 5; ++i)
	{
		if (this->rtspTxt[end + 2 + i] != RTSPFLAG[i])
			return false;
	}
	rtsprequstcmd.assign(&this->rtspTxt[0], end - begin - 1);
	return true;
}

int rtsp_parser::parser_response()
{
	vector<char>::size_type tokenBeginPos = 0;
	vector<char>::size_type tokenEndPos;
	
	string sDebug;
	sDebug.assign( &rtspTxt[0], rtspTxtSize);
	//OutputDebugString(sDebug.c_str());
	
	for(;;)
	{
		tokenEndPos = get_token(tokenBeginPos, true);
		if(is_rtsp_res(tokenBeginPos, tokenEndPos))
		{ /* RTSP/1.0 200 OK */
			//status code
			tokenBeginPos = next_token(tokenEndPos);
			if (tokenBeginPos >= this->rtspTxtSize)
				return -12;
			tokenEndPos = get_token(tokenBeginPos, true);
			
			this->statusCode = token_to_integer(tokenBeginPos, tokenEndPos);
			tokenBeginPos = next_line(tokenEndPos);
			if (tokenBeginPos >= this->rtspTxtSize)
				return -13;
			//OutputDebugString("**********is_rtsp_res::RTSP/1.0 200 OK");
			continue;
		}
		else if (is_rtsp_head(tokenBeginPos, tokenEndPos))
		{ 
			string headName, headValue;
			token_to_string(tokenBeginPos, tokenEndPos, headName);
			tokenBeginPos = next_token(tokenEndPos);
			if (tokenBeginPos >= this->rtspTxtSize)
				return -14;
			tokenEndPos = get_token(tokenBeginPos, false);
			token_to_string(tokenBeginPos, tokenEndPos, headValue);
			if (headName == "Transport")
			{
				this->transport = headValue;
			}
			else if (headName == "CSeq" )
			{
				//CSeq: 2
				this->responsecseq = headValue;
			}
			else if (headName == "Public" )
			{
				this->rtsp_public = headValue; 
			}
			else if (headName == "Session" )
			{
				//Session: 2305275474;timeout=60
				this->sessionTxt = headValue;
			}
			else if (headName == "Scale")
			{
				this->rtsp_scale = atof(headValue.c_str());
			}
			else if (headName == "Range" )
			{
				//Range: npt=0-
				this->sresponserange = headValue;
			}
			else if (headName == "Date" )
			{
				//Date: Fri, Sep 28 2012 04:34:56 GMT
				this->setupDate = headValue;
			}
			else if (headName == "Event-Type")
			{
				this->rtsp_announceEventType = headValue; 
			}
			else if ( headName == "Content-Base")
			{
				this->rtsp_context_base = headValue;
			}		
			else if (headName == "Content-Length")
			{
				contentLength = atoi(headValue.c_str());
			}
			tokenBeginPos = next_line(tokenEndPos);
			if (tokenBeginPos >= this->rtspTxtSize)
				return -15;
// 			std::string ssss = "*****************is_rtsp_head::find response head::\r\n";
// 			ssss += headName;
// 			ssss += "=";
// 			ssss += headValue;
// 			ssss += "\r\n";
// 			OutputDebugString(ssss.c_str());
			continue;
		}
		else if(is_rtsp_headend(tokenBeginPos, tokenEndPos))
		{ /* \r\n */
			this->payloadBeginPos = next_line(tokenEndPos);
			if ((this->contentLength + this->payloadBeginPos  ) > this->rtspTxtSize ){
				//OutputDebugString("*******************need more bytes\r\n");
				return 0; //need more bytes
			}
			//cout << "find reponse head end (" << tokenEndPos << ":" << this->payloadBeginPos << ")" << endl;
			//string s; this->sdp(s)
			//cout << s << endl;
			//OutputDebugString("*******************reponse head end\r\n");
			break;
		}
		else
		{
			//OutputDebugString("*******************return[-16]\r\n");
			return -16;
		}
	}
	return (int)(this->contentLength + this->payloadBeginPos  );
}
int rtsp_parser::GetCode()
{
	return this->statusCode;
}
bool rtsp_parser::is_sdp_payload()
{
	if ((this->payloadBeginPos < this->rtspTxt.size()) && this->rtspTxt[this->payloadBeginPos] == 'v') 
		return true;
	return false;
}
long rtsp_parser::GetSdpLen()
{
	return (long)contentLength;
}
void rtsp_parser::GetSdp(string & outString)
{
	int len = (int)(this->rtspTxtSize - this->payloadBeginPos);
	if (len < (int)this->contentLength)
		return;
	outString.assign(&this->rtspTxt[this->payloadBeginPos], this->contentLength);
}

void rtsp_parser::rtsp_setupdate(std::string & outString)
{
	outString = setupDate;
}

std::string  rtsp_parser::Get_Rtsp_Range()
{
	return  sresponserange;
}

void rtsp_parser::rtsp_request_range(std::string & outString)
{
	outString = srequstrange;
}

vector<char>::size_type rtsp_parser::get_token(size_type begin, bool useSpace)
{
	size_type n;
	for(n = begin + 1; n < this->rtspTxtSize; n++ ){
		if (useSpace && this->rtspTxt[n] == ' ')
			return n - 1;
		else if (this->rtspTxt[n] == '\r')
			return n - 1;
		else if( this->rtspTxt[n] == '\n')
			return n;
	}
	return rtspTxtSize -1; /* bad token */
}
vector<char>::size_type rtsp_parser::next_token(size_type end)
{
	if (this->rtspTxt[end] == '\n') 
		return end + 1;
	
	size_type n;
	for(n = end + 1; n < this->rtspTxtSize; n++ ){
		if (this->rtspTxt[n] == ' ')
			return n + 1;
		else if( this->rtspTxt[n] == '\r')
			return n;
	}
	return rtspTxtSize; /* bad token */
}
vector<char>::size_type rtsp_parser::next_line(size_type end)
{
	if (this->rtspTxt[end] == '\n') 
		return end + 1;
	size_type n;
	for(n = end + 1; (n + 1) < this->rtspTxtSize; n++ ){
		if( this->rtspTxt[n] == '\r' && this->rtspTxt[n+1] == '\n')
			return n + 2;
	}
	return rtspTxtSize;
}
int rtsp_parser::token_to_integer(size_type begin, size_type end)
{
	int len = (int)(end - begin + 1);
	if (len <= 0) 
		return 0;
	string s;
	s.assign(&this->rtspTxt[begin], len);
	return atoi(s.c_str());
}
void rtsp_parser::token_to_string(size_type begin, size_type end, std::string & outString)
{
	size_type len = end - begin + 1;
	if (len <= 0)
		return;
	if(this->rtspTxt[end] == ':')
		len = len -1;
	//outString.reserve(len + 1);
	outString.assign(&this->rtspTxt[begin], len);
}
bool rtsp_parser::is_rtsp_res(size_type begin, size_type end)
{
	// RTSP/1.0 (8Bytes)
	if ((end - begin) != 7)
		return false;
	const char * RTSP_RESPONSE_KEYWORD = "RTSP/1.0";
	for(size_type n = 0; n <= 7; n++){
		if (this->rtspTxt[begin+n] != RTSP_RESPONSE_KEYWORD[n])
			return false;
	}
	return true;
}
bool rtsp_parser::is_rtsp_head(size_type begin, size_type end)
{
	if( (end - begin) <= 1 )
		return false;
	if (this->rtspTxt[end] == ':')
		return true;
	return false;
}
bool rtsp_parser::is_rtsp_headend(size_type begin, size_type end)
{
	if( (end - begin) != 1 )
		return false;
	if (this->rtspTxt[begin] == '\r' && this->rtspTxt[end] == '\n')
		return true;
	return false;
}

bool rtsp_parser::has_transport_head()
{
	return !this->transport.empty();
}
int rtsp_parser::GetCastStype()
{
	if ( strstr(transport.c_str(),"unicast") != NULL )
	{
		return 1;
	}
	else if ( strstr(transport.c_str(),"multicast") != NULL )
	{
		return 2;
	}
	else
		return -1;
}
int rtsp_parser::GetSdpIPStype()
{
	if ( transport == "" )
	{

	}
	
	if ( strstr(transport.c_str(),"RTP/AVP/TCP") != NULL )
	{
		return 1;
	}
	else if ( strstr(transport.c_str(),"RTP/AVP") != NULL )
	{
		return 2;
	}
	else
		return -1;
}
int rtsp_parser::server_tcp_port()
{
	string key("interleaved=");
	string::size_type begin, end;
	begin = transport.find(key);
	if (begin == string::npos)
		return 0;
	begin += key.length();
	end = transport.find("-", begin);
	if (end == string::npos)
		return 0;
	string temp;
	temp = transport.substr(begin, end - begin);
	return atoi(temp.c_str());
}

int rtsp_parser::server_udp_port()
{
	string key("server_port=");
	string::size_type begin, end;
	begin = transport.find(key);
	if (begin == string::npos)
		return 0;
	begin += key.length();
	end = transport.find("-", begin);
	if (end == string::npos)
		return 0;
	string temp;
	//cout << "SERVER PORT: " << transport.substr(begin, end - begin) << endl;
	temp = transport.substr(begin, end - begin);
	
	return atoi(temp.c_str());
}
int rtsp_parser::client_udp_port()
{
	string key("client_port=");
	string::size_type begin, end;
	begin = transport.find(key);
	if (begin == string::npos)
		return 0;
	begin += key.length();
	end = transport.find("-", begin);
	if (end == string::npos)
		return 0;
	string temp;
	//cout << "SERVER PORT: " << transport.substr(begin, end - begin) << endl;
	temp = transport.substr(begin, end - begin);

	return atoi(temp.c_str());
}
bool rtsp_parser::has_session_head()
{
	return !this->sessionTxt.empty();
}
std::string rtsp_parser::GetSession()
{
	std::string OurString;
	string::size_type end;
	end = sessionTxt.find(";");
	if (end == string::npos)
		OurString = this->sessionTxt;
	else
		OurString = this->sessionTxt.substr(0, end);
	
	return OurString;
	//cout << "Session = [" << outString << "]" << endl;
}
