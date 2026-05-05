#ifndef SDP_PARSER_H
#define SDP_PARSER_H

#include <vector>
#include <string>

class sdp_parser {

public:
	sdp_parser(const std::string & sdp);
	~sdp_parser();
	bool parser();
	std::string GetSdpControl(){ return m_szSdpControl;}
	int GetSdpIPStype()
	{
		if ( m_szSdpIPStype == "RTP/AVP/TCP" )
		{
			return 1;
		}
		else if (  m_szSdpIPStype == "RTP/AVP" )
		{
			return 2;
		}
		else
			return -1;
	}
	std::string GetSdpSource();

	// 1 TCP  2 UDP
	int GetSdpProtocolStype();
	int get_stream_count();

	
protected:
	std::vector<char>::size_type next_line(std::vector<char>::size_type curLineBegin);
	void get_tokens(std::vector<char>::size_type tokenBegin, std::vector<std::string> & outTokens);
private:
	std::vector<char> sdpTxt;
	std::string m_szSdpControl;
	std::string m_szSdpIPStype;
	std::string m_szSource;
	std::string m_szSeverPort;
	std::string m_szProtocolStype;
};

#endif // SDP_PARSER_H
