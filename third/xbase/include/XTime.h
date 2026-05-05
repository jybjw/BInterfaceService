// 2008-03-06
// XTime.h
// 
// 时间类

#pragma once

#ifndef _X_TIME_H_
#define _X_TIME_H_

#include "XDefine.h"
#include "XTimeSpan.h"

namespace xbase {

std::string Time2Str(time_t oneTime);
bool Str2Time(time_t& retTime, const std::string& szTime);
////////////////////////////////////////////////////////////////////////////////
// XTime
////////////////////////////////////////////////////////////////////////////////
class XBASE_API XTime
{
public:
	enum Style
	{
		YMDHMS_,		/* 2010-9-29 9:12:8 */
		YMDHMS_0,		/* 2010-09-29 09:12:08 */
		YMD_,			/* 2010-9-29 */
		YMD_0,			/* 2010-09-29 */
		HMS_,			/* 9:12:8 */
		HMS_0,			/* 09:12:08 */
		YMDHMS,			/* 20100929091208 */
		YMD,			/* 20100929 */
		HMS,			/* 091208 */
		MD,				/* 0929 */
		YMDWHMS			/* 2010092903091208 */
	};

	static XTime ZeroTime;
	static XTime MaxTime;
	static XTime ServerStartTime;

public:
	XTime(void);
	XTime(const XTime& t);
	XTime(time_t sec, uint32 usec = 0);
	XTime(const struct tm& t);
	XTime(const XTimeSpan& t);
	XTime(double d);
	~XTime(void);

	void Set(time_t sec, uint32 usec = 0);
	void Set(const struct tm& t);
	void Set(const XTimeSpan& t);
	void Set(double d);

	// seconds since 1970-01-01 00:00:00
	time_t sec(void) const { return m_sec; }
	// microseconds since the second
	uint32 usec(void) const { return m_usec; }
	// seconds after the minute - [0,59]
	int local_sec(void) const { return m_tm.tm_sec; }
	// minutes after the hour - [0,59]
	int local_min(void) const { return m_tm.tm_min; }
	// hours since midnight - [0,23]
	int local_hour(void) const { return m_tm.tm_hour; }
	// day of the month - [1,31]
	int local_mday(void) const { return m_tm.tm_mday; }
	// months since January - [1,12]
	int local_mon(void) const { return m_tm.tm_mon + 1; }
	// years - [1900, ]
	int local_year(void) const { return m_tm.tm_year + 1900; }
	// days since Sunday - [0,6]
	int local_wday(void) const { return m_tm.tm_wday; }
	// days since January 1 - [0,365]
	int local_yday(void) const { return m_tm.tm_yday; }

public:
	operator timeval() const;
	operator XTimeSpan() const;
	operator tm() const;
	operator const tm *() const;
	operator double() const;

	XTime& operator = (const XTime& t);
	XTime& operator = (const XTimeSpan& ts);
	XTime& operator = (const struct tm& t);
	XTime& operator += (const XTimeSpan& ts);
	XTime& operator -= (const XTimeSpan& ts);

	friend XBASE_API bool operator <  (const XTime& t1, const XTime& t2);
	friend XBASE_API bool operator >  (const XTime& t1, const XTime& t2);
	friend XBASE_API bool operator <= (const XTime& t1, const XTime& t2);
	friend XBASE_API bool operator >= (const XTime& t1, const XTime& t2);
	friend XBASE_API bool operator == (const XTime& t1, const XTime& t2);
	friend XBASE_API bool operator != (const XTime& t1, const XTime& t2);
	friend XBASE_API XTimeSpan operator - (const XTime& t1, const XTime& t2);

public:
	// 构造时是否有错
	BOOL IsErr(void) { return m_bErr; };
	// 根据指定风格打印
	string ToString(int style = YMDHMS_0);

public:
	// 支持两种格式
	// 格式1: 2008-03-12 15:01:12
	// 格式2: 20080312150112
	static XTime TryParse(const string& strTime);

	static std::string Time2Str(time_t oneTime);
	// 获取时区(-12 ~ 13)
	static int LocalTimeZone();
	// 获取服务启动以来经历的时间
	static XTimeSpan RunningTime(void);

private:
	void _fullerrortime();

private:
	time_t		m_sec;		// 秒部分
	uint32		m_usec;		// 微秒部分
	struct tm	m_tm;		// 时间日历表示(本地表示)
	bool		m_bErr;		// 是否出错
};

} // namespace xbase

using namespace xbase;

#endif//_X_TIME_H_

