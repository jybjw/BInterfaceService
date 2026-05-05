// 20010-09-29
// XTimeSpan.h
// 
//  ±º‰∂Œ¿‡

#pragma once

#ifndef _X_TIME_SPAN_H_
#define _X_TIME_SPAN_H_

#include "XDefine.h"

namespace xbase {
	
class XBASE_API XTimeSpan
{
public:
	XTimeSpan();
	XTimeSpan(const XTimeSpan& t);
	XTimeSpan(long sec, long usec = 0);
	XTimeSpan(const timeval& tv);
	XTimeSpan(double d);
	~XTimeSpan();

	void Set(long sec, long usec);
	void Set(const timeval& tv);
	void Set(double d);

	long   sec() const;
	void   sec(long sec);
	long   usec() const;
	void   usec(long usec);
	void   FromMicroseconds(int64 usec);
	void   FromMilliseconds(int64 msec);
	int64  ToMicroseconds() const;
	int64  ToMilliseconds() const;
	long   ToSeconds();
	string ToString();

	operator timeval() const;
	operator const timeval *() const;
	operator double() const;

	XTimeSpan& operator += (const XTimeSpan& t);
	XTimeSpan& operator -= (const XTimeSpan& t);
	XTimeSpan& operator =  (const XTimeSpan& t);

	friend XBASE_API bool operator <  (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API bool operator >  (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API bool operator <= (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API bool operator >= (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API bool operator == (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API bool operator != (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API XTimeSpan operator + (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API XTimeSpan operator - (const XTimeSpan& t1, const XTimeSpan& t2);
	friend XBASE_API XTimeSpan operator * (const XTimeSpan& t, double d);
	friend XBASE_API XTimeSpan operator * (double d, const XTimeSpan& t);
	friend XBASE_API XTimeSpan operator / (const XTimeSpan& t, double d);

private:
	void _normalize();

private:
	timeval		m_tv;
};

}//namespace xbase

using namespace xbase;

#endif//_X_TIME_SPAN_H_
