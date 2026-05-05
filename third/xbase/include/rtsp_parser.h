#ifndef RTSP_PARSER_H
#define RTSP_PARSER_H
#include <vector>
#include <string>
class rtsp_parser {

public:
	rtsp_parser(const char * info, std::size_t len);
	~rtsp_parser();
	typedef std::vector<char>::size_type size_type;
	int parser_response();
	int parser_request();
	int GetCode();
	/* describe response */
	std::string Get_ContextBase(){return rtsp_context_base;}
	bool is_sdp_payload();
	void GetSdp(std::string & outString);
	long GetSdpLen();
	/* setup response */
	bool has_transport_head();
	int server_udp_port();
	int server_tcp_port();
	int client_udp_port();
	void rtsp_setupcseq(std::string & outString);
	bool has_session_head();
	std::string GetSession();
	void rtsp_setupdate(std::string & outString);
	/*ANNOUNCE request*/
	std::string rtsp_requstcmd();
	std::string rtsp_seq();
	std::string rtsp_eventtype();
	std::string Get_Rtsp_Range();
	void rtsp_request_range(std::string & outString);
	/*options*/
	std::string GetPublic(){ return rtsp_public;}
	int GetSdpIPStype();

	/*play*/
	double GetScale(){return rtsp_scale;}
	/*1 npt  2 smpte 3 utc */
	std::string GetAnnounceStype(){return rtsp_announceEventType;}

	int GetCastStype();
protected:
	 size_type get_token(size_type begin, bool useSpace);
	 size_type next_token(size_type end);
	 size_type next_line(size_type end);
	 int token_to_integer(size_type begin, size_type end);
	 void token_to_string(size_type begin, size_type end, std::string & outString);
	 bool is_rtsp_res(size_type begin, size_type end);
	 bool is_rtsp_head(size_type begin, size_type end);
	 bool is_rtsp_headend(size_type begin, size_type end);
	 bool is_rtsp_requst(size_type begin, size_type end);
	 
private:
	std::vector<char> rtspTxt;
	size_type rtspTxtSize;
	int statusCode;
	size_type contentLength;
	size_type payloadBeginPos;
	std::string transport;
	std::string sessionTxt;
	std::string setupDate;
	std::string responsecseq;
	//rtsp收到请求指令ANNOUNCE
	std::string rtsprequstcmd;
	std::string requstcseq;
	std::string rtspeventtype;
	std::string srequstrange;//收到的对方发过来的请求消息
	std::string sresponserange;//收到的对方发过来的回应消息


	std::string rtsp_public;
	std::string rtsp_context_base;
	std::string rtsp_protocoltype;
	double  rtsp_scale;

	std::string rtsp_announceEventType;
};

#endif // RTSP_PARSER_H
