// 2008-03-06
// XTime.cpp
// 
// 时间类


#include "XTime.h"

namespace xbase {

string Time2Str(time_t oneTime)
{
	struct tm* pTm = localtime(&oneTime);
	char buf[64] = {0};
	sprintf(buf, "%04d-%02d-%02d %02d:%02d:%02d", pTm->tm_year + 1900, pTm->tm_mon + 1, pTm->tm_mday,
		pTm->tm_hour, pTm->tm_min,  pTm->tm_sec);

	return string(buf);
}


// 2010-04-21 18:20:30
bool Str2Time(time_t& retTime, const string& szTime)
{
	if(szTime.size() != 19)
		return false;
	tm TM;
	memset(&TM, 0, sizeof(TM));
	//year
	TM.tm_year = atoi(szTime.substr(0, 4).c_str()) - 1900;
	//mon
	string szMon = szTime.substr(5, 2);
	if(szMon.at(0) == '0')
	{
		TM.tm_mon = atoi(szMon.substr(1, 1).c_str()) - 1;
	}
	else
	{
		TM.tm_mon = atoi(szMon.c_str()) - 1;
	}
	//day
	string szDay = szTime.substr(8, 2);
	if(szDay.at(0) == '0')
	{
		TM.tm_mday = atoi(szDay.substr(1, 1).c_str());
	}
	else
	{
		TM.tm_mday = atoi(szDay.c_str());
	}
	//hour
	string szHour = szTime.substr(11, 2);
	if(szHour.at(0) == '0')
	{
		TM.tm_hour = atoi(szHour.substr(1, 1).c_str());
	}
	else
	{
		TM.tm_hour = atoi(szHour.c_str());
	}
	//minute
	string szMin = szTime.substr(14, 2);
	if(szMin.at(0) == '0')
	{
		TM.tm_min = atoi(szMin.substr(1, 1).c_str());
	}
	else
	{
		TM.tm_min = atoi(szMin.c_str());
	}
	//second
	string szSec = szTime.substr(17, 2);
	if(szSec.at(0) == '0')
	{
		TM.tm_sec = atoi(szSec.substr(1, 1).c_str());
	}
	else
	{
		TM.tm_sec = atoi(szSec.c_str());
	}

	time_t tmp = mktime(&TM);
	if(tmp == -1)
		return false;
	retTime = tmp;

	return true;
}


// time_t --> struct tm
static bool XTime_LocalTime(struct tm &_Tm, const time_t &_Time)
{
#ifdef __WINDOWS__
	return (0 == localtime_s(&_Tm, &_Time));
#endif//__WINDOWS__
#ifdef __GNUC__
	return (NULL != localtime_r(&_Time, &_Tm));
#endif// __GNUC__
}

static void XTime_NowTime(time_t& sec, uint32& usec)
{
#ifdef __WINDOWS__
	SYSTEMTIME st = {0};
	GetLocalTime(&st);
	usec = st.wMilliseconds * 1000;
	sec  = time(NULL);
#endif//__WINDOWS__
#ifdef __GNUC__
	struct timeval tv = {0};
	gettimeofday(&tv, NULL);
	usec = tv.tv_usec;
	sec  = tv.tv_sec;
#endif// __GNUC__
	return;
}

////////////////////////////////////////////////////////////////////////////////
// XTime
////////////////////////////////////////////////////////////////////////////////
XTime XTime::ZeroTime(0, 0);

XTime XTime::MaxTime((time_t)0X7FFFFFFF, 999999);

XTime XTime::ServerStartTime;

XTime::XTime(void)
{
	time_t sec = 0;
	uint32 usec = 0;
	XTime_NowTime(sec, usec);
	Set(sec, usec);
}

XTime::XTime(const XTime &temp)
{
	memcpy(this, &temp, sizeof(XTime));
};

XTime::XTime(time_t sec, uint32 usec)
{
	Set(sec, usec);
}

XTime::XTime(const struct tm &t)
{
	Set(t);
}

XTime::XTime(const XTimeSpan& t)
{
	Set(t);
}

XTime::XTime(double d)
{
	Set(d);
}

XTime::~XTime(void)
{
	// empty
}

void XTime::Set(time_t sec, uint32 usec/* = 0*/)
{
	m_bErr = !XTime_LocalTime(m_tm, sec);
	if (m_bErr)
	{
		_fullerrortime();
		return;
	}
	m_sec = sec;
	m_usec = usec;
	return;
}

void XTime::Set(const struct tm& t)
{
	m_sec = mktime((struct tm *)&t);
	if ((time_t)-1 == m_sec)
	{
		_fullerrortime();
		return;
	}
	m_usec = 0;
	m_bErr = false;
	m_tm = t;
	return;
}

void XTime::Set(const XTimeSpan& ts)
{
	if ((double)ts < 0.0)
	{
		_fullerrortime();
		return;
	}

	Set(ts.sec(), ts.usec());
	return;
}

void XTime::Set(double d)
{
	if (d < 0.0)
	{
		_fullerrortime();
		return;
	}

	XTimeSpan ts(d);
	Set(ts.sec(), ts.usec());
	return;
}

XTime::operator timeval() const
{
	timeval tv = {};
	tv.tv_sec = (long)m_sec;
	tv.tv_usec = usec();
	return tv;
}

XTime::operator tm() const
{
	return m_tm;
}

XTime::operator XTimeSpan() const
{
	XTimeSpan ts((long)m_sec, m_usec);
	return ts;
}

XTime::operator const tm *() const
{
	return &m_tm;
}

XTime::operator double() const
{
	XTimeSpan ts((long)m_sec, m_usec);
	return (double)ts;
}

XTime& XTime::operator = (const XTime& t)
{
	if (this != &t)
	{
		memcpy(this, &t, sizeof(t));
	}
	return *this;
}

XTime& XTime::operator = (const XTimeSpan& ts)
{
	Set(ts);
	return *this;
}

XTime& XTime::operator = (const struct tm& t)
{
	Set(t);
	return *this;
}

XTime& XTime::operator += (const XTimeSpan& ts)
{
	XTimeSpan t((long)m_sec, m_usec);
	t += ts;
	Set(t);
	return *this;
}

XTime& XTime::operator -= (const XTimeSpan& ts)
{
	XTimeSpan t((long)m_sec, m_usec);
	t -= ts;
	Set(t);
	return *this;
}

// 根据指定风格打印
string XTime::ToString(int style)
{
	char str[64];

	if (m_bErr)
	{
		return "0000-00-00 00:00:00";
	}

	switch (style)
	{
	case YMDHMS_:
		sprintf(str, "%d-%d-%d %d:%d:%d", 
			m_tm.tm_year + 1900, m_tm.tm_mon + 1, m_tm.tm_mday, 
			m_tm.tm_hour, m_tm.tm_min, m_tm.tm_sec
			);
		break;
	case YMD_:
		sprintf(str, "%d-%d-%d", 
			m_tm.tm_year + 1900, m_tm.tm_mon + 1, m_tm.tm_mday
			);
		break;
	case YMD_0:
		sprintf(str, "%04d-%02d-%02d", 
			m_tm.tm_year + 1900, m_tm.tm_mon + 1, m_tm.tm_mday
			);
		break;
	case HMS_:
		sprintf(str, "%d:%d:%d", 
			m_tm.tm_hour, m_tm.tm_min, m_tm.tm_sec
			);
		break;
	case HMS_0:
		sprintf(str, "%02d:%02d:%02d", 
			m_tm.tm_hour, m_tm.tm_min, m_tm.tm_sec
			);
		break;
	case YMDHMS:
		sprintf(str, "%04d%02d%02d%02d%02d%02d", 
			m_tm.tm_year + 1900, m_tm.tm_mon + 1, m_tm.tm_mday, 
			m_tm.tm_hour, m_tm.tm_min, m_tm.tm_sec
			);
		break;
	case YMD:
		sprintf(str, "%04d%02d%02d", 
			m_tm.tm_year + 1900, m_tm.tm_mon + 1, m_tm.tm_mday
			);
		break;
	case HMS:
		sprintf(str, "%02d%02d%02d", 
			m_tm.tm_hour, m_tm.tm_min, m_tm.tm_sec
			);
		break;
	case MD:
		sprintf(str, "%02d%02d", 
			m_tm.tm_mon + 1, m_tm.tm_mday
			);
		break;
	case YMDWHMS:
		sprintf(str, "%04d%02d%02d%02d%02d%02d%02d", 
			m_tm.tm_year + 1900, m_tm.tm_mon + 1, m_tm.tm_mday, 
			m_tm.tm_wday == 0 ? 7 : m_tm.tm_wday,
			m_tm.tm_hour, m_tm.tm_min, m_tm.tm_sec
			);
		break;
	case YMDHMS_0:
	default:
		sprintf(str, "%04d-%02d-%02d %02d:%02d:%02d", 
			m_tm.tm_year + 1900, m_tm.tm_mon + 1, m_tm.tm_mday, 
			m_tm.tm_hour, m_tm.tm_min, m_tm.tm_sec
			);
		break;
	}
	return str;
}

XTime XTime::TryParse(const string& strTime)
{
	XTime t;
	struct tm theTm = {};

	// 尝试使用第一种格式解析
	int ret = sscanf(strTime.c_str(), " %d - %d - %d %d : %d : %d", 
					&theTm.tm_year, &theTm.tm_mon, &theTm.tm_mday, &theTm.tm_hour, &theTm.tm_min, &theTm.tm_sec);
	if (ret != 6)
	{
		// 尝试使用第二种格式解析
		ret = sscanf(strTime.c_str(), "%4d%2d%2d%2d%2d%2d", 
					&theTm.tm_year, &theTm.tm_mon, &theTm.tm_mday, &theTm.tm_hour, &theTm.tm_min, &theTm.tm_sec);
		if (ret != 6)
		{
			t.Set(-1.0);
			return t;
		}
	}

 	if (theTm.tm_mon  > 12 ||
 		theTm.tm_mday > 31 ||
 		theTm.tm_hour > 23 ||
 		theTm.tm_min  > 59 ||
 		theTm.tm_sec  > 59)
 	{
 		t.Set(-1.0);
 		return t;
 	}

	theTm.tm_year -= 1900;
	theTm.tm_mon -= 1;
	t.Set(theTm);
	return t;
}

string XTime::Time2Str(time_t oneTime)
{
	tm tmpTm;
	tm* pTm = &tmpTm;
#ifdef WIN32
	localtime_s(pTm ,&oneTime);
#else
	pTm = localtime(&oneTime);
	memcpy(&tmpTm, pTm, sizeof(tmpTm));
	pTm = &tmpTm;
#endif // WIN32
	char buf[24] = {0};
	sprintf(buf, "%04d-%02d-%02d %02d:%02d:%02d", 
		pTm->tm_year + 1900, 
		pTm->tm_mon + 1,
		pTm->tm_mday, 
		pTm->tm_hour,
		pTm->tm_min,
		pTm->tm_sec
		);

	return buf;
}

int XTime::LocalTimeZone()
{
	struct tm tm1 = {};
	time_t t_time = 24 * 3600;

	XTime_LocalTime(tm1, t_time);
	return (tm1.tm_mday - 1) * 24 + tm1.tm_hour - 24;
}

XTimeSpan XTime::RunningTime(void)
{
	XTime now;
	XTimeSpan t1((long)now.sec(), now.usec());
	XTimeSpan t2((long)XTime::ServerStartTime.sec(), XTime::ServerStartTime.usec());
	return t1 - t2;
}

void XTime::_fullerrortime()
{
	m_sec = 0;
	m_usec = 0;
	m_bErr = true;
	memset(&m_tm, 0, sizeof(m_tm));
	return;
}

bool operator < (const XTime& t1, const XTime& t2)
{
	if ((t1.m_sec < t2.m_sec) || ((t1.m_sec == t2.m_sec) && (t1.m_usec < t2.m_usec)))
		return true;
	else
		return false;
}

bool operator > (const XTime& t1, const XTime& t2)
{
	if ((t1.m_sec > t2.m_sec) || ((t1.m_sec == t2.m_sec) && (t1.m_usec > t2.m_usec)))
		return true;
	else
		return false;
}

bool operator <= (const XTime& t1, const XTime& t2)
{
	if ((t1.m_sec < t2.m_sec) || ((t1.m_sec == t2.m_sec) && (t1.m_usec <= t2.m_usec)))
		return true;
	else
		return false;
}

bool operator >= (const XTime& t1, const XTime& t2)
{
	if ((t1.m_sec > t2.m_sec) || ((t1.m_sec == t2.m_sec) && (t1.m_usec >= t2.m_usec)))
		return true;
	else
		return false;
}

bool operator == (const XTime& t1, const XTime& t2)
{
	if ((t1.m_sec == t2.m_sec) && (t1.m_usec == t2.m_usec))
		return true;
	else
		return false;
}

bool operator != (const XTime& t1, const XTime& t2)
{
	if ((t1.m_sec != t2.m_sec) || (t1.m_usec != t2.m_usec))
		return true;
	else
		return false;
}

XTimeSpan operator - (const XTime& t1, const XTime& t2)
{
	XTimeSpan ts1((long)t1.sec(), t1.usec());
	XTimeSpan ts2((long)t2.sec(), t2.usec());
	return ts1 - ts2;
}

} // namespace xbase
