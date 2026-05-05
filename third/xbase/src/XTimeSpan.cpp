// 20010-09-29
// XTimeSpan.cpp
// 
// Ê±¼ä¶ÎÀà

#include "XTimeSpan.h"

namespace xbase {
	
XTimeSpan::XTimeSpan()
{
	Set(0, 0);
}

XTimeSpan::XTimeSpan(const XTimeSpan& t)
{
	Set(t.m_tv);
}

XTimeSpan::XTimeSpan(long sec, long usec/* = 0*/)
{
	Set(sec, usec);
}

XTimeSpan::XTimeSpan(const timeval& tv)
{
	Set(tv);
}

XTimeSpan::XTimeSpan(double d)
{
	Set(d);
}

XTimeSpan::~XTimeSpan()
{
	// empty
}

void XTimeSpan::Set(long sec, long usec)
{
	m_tv.tv_sec = sec;
	m_tv.tv_usec = usec;
	_normalize();
	return;
}

void XTimeSpan::Set(const timeval& tv)
{
	m_tv.tv_sec = tv.tv_sec;
	m_tv.tv_usec = tv.tv_usec;
	_normalize();
	return;
}

void XTimeSpan::Set(double d)
{
	long l = (long)d;
	m_tv.tv_sec = l;
	if (d > 0.0)
		m_tv.tv_usec = (long)((d - (double)l) * 1000000.0 + 0.5);
	else
		m_tv.tv_usec = (long)((d - (double)l) * 1000000.0 - 0.5);
	_normalize();
	return;
}

long XTimeSpan::sec() const
{
	return m_tv.tv_sec;
}

void XTimeSpan::sec(long sec) 
{
	m_tv.tv_sec = sec;
	_normalize();
	return;
}

long XTimeSpan::usec() const
{
	return m_tv.tv_usec;
}

void XTimeSpan::usec(long usec)
{
	m_tv.tv_usec = usec;
	_normalize();
	return;
}

void XTimeSpan::FromMicroseconds(int64 usec)
{
	m_tv.tv_sec = (long)(usec / 1000000);
	m_tv.tv_usec = (long)(usec % 1000000);
	return;
}

void XTimeSpan::FromMilliseconds(int64 msec)
{
	m_tv.tv_sec = (long)(msec / 1000);
	m_tv.tv_usec = (long)((msec % 1000) * 1000);
	return;
}

int64 XTimeSpan::ToMicroseconds() const
{
	int64 usec = (int64)m_tv.tv_sec;
	usec *= 1000000;
	usec += m_tv.tv_usec;
	return usec;
}

int64 XTimeSpan::ToMilliseconds() const
{
	int64 msec = (int64)m_tv.tv_sec;
	msec *= 1000;
	if (m_tv.tv_usec > 0)
		msec += ((m_tv.tv_usec + 500) / 1000);
	else
		msec += ((m_tv.tv_usec - 500) / 1000);
	return msec;
}

long XTimeSpan::ToSeconds()
{
	long sec = m_tv.tv_sec;
	if (m_tv.tv_usec > 0)
		sec += ((m_tv.tv_usec + 500000) / 1000000);
	else
		sec += ((m_tv.tv_usec - 500000) / 1000000);
	return sec;
}

string XTimeSpan::ToString()
{
	char buf[64];
	snprintf(buf, 63, "%.6f", (double)*this);
	return buf;
}

XTimeSpan::operator timeval() const
{
	return m_tv;
}

XTimeSpan::operator const timeval *() const
{
	return &m_tv;
}

XTimeSpan::operator double() const
{
	double d = (double)m_tv.tv_usec;
	d /= 1000000.0;
	d += (double)m_tv.tv_sec;
	return d;
}

XTimeSpan& XTimeSpan::operator += (const XTimeSpan& t)
{
	this->Set(this->sec() + t.sec(), this->usec() + t.usec());
	return *this;
}

XTimeSpan& XTimeSpan::operator -= (const XTimeSpan& t)
{
	this->Set(this->sec() - t.sec(), this->usec() - t.usec());
	return *this;
}

XTimeSpan& XTimeSpan::operator =  (const XTimeSpan& t)
{
	if (this != &t)
	{
		Set(t.m_tv);
	}
	return *this;
}

void XTimeSpan::_normalize()
{
	m_tv.tv_sec += m_tv.tv_usec / 1000000;
	m_tv.tv_usec %= 1000000;
	if (m_tv.tv_sec > 0 && m_tv.tv_usec < 0)
	{
		m_tv.tv_sec--;
		m_tv.tv_usec += 1000000;
	}
	else if (m_tv.tv_sec < 0 && m_tv.tv_usec > 0)
	{
		m_tv.tv_sec++;
		m_tv.tv_usec -= 1000000;
	}
	return;
}


 bool operator < (const XTimeSpan& t1, const XTimeSpan& t2)
 {
 	if ((t1.m_tv.tv_sec < t2.m_tv.tv_sec) ||
 		((t1.m_tv.tv_sec == t2.m_tv.tv_sec) && 
 		(t1.m_tv.tv_usec < t2.m_tv.tv_usec)))
 		return true;
 	return false;
 }

bool operator > (const XTimeSpan& t1, const XTimeSpan& t2)
{
	if ((t1.m_tv.tv_sec > t2.m_tv.tv_sec) ||
		((t1.m_tv.tv_sec == t2.m_tv.tv_sec) && 
		(t1.m_tv.tv_usec > t2.m_tv.tv_usec)))
		return true;
	return false;
}

bool operator <= (const XTimeSpan& t1, const XTimeSpan& t2)
{
	if ((t1.m_tv.tv_sec < t2.m_tv.tv_sec) ||
		((t1.m_tv.tv_sec == t2.m_tv.tv_sec) && 
		(t1.m_tv.tv_usec <= t2.m_tv.tv_usec)))
		return true;
	return false;
}

bool operator >= (const XTimeSpan& t1, const XTimeSpan& t2)
{
	if ((t1.m_tv.tv_sec > t2.m_tv.tv_sec) ||
		((t1.m_tv.tv_sec == t2.m_tv.tv_sec) && 
		(t1.m_tv.tv_usec >= t2.m_tv.tv_usec)))
		return true;
	return false;
}

bool operator == (const XTimeSpan& t1, const XTimeSpan& t2)
{
	if ((t1.m_tv.tv_sec == t2.m_tv.tv_sec) && 
		(t1.m_tv.tv_sec == t2.m_tv.tv_sec))
		return true;
	return false;
}

bool operator != (const XTimeSpan& t1, const XTimeSpan& t2)
{
	if ((t1.m_tv.tv_sec != t2.m_tv.tv_sec) || 
		(t1.m_tv.tv_sec != t2.m_tv.tv_sec))
		return true;
	return false;
}

XTimeSpan operator + (const XTimeSpan& t1, const XTimeSpan& t2)
{
	XTimeSpan tmp(t1);
	tmp += t2;
	return tmp;
}

XTimeSpan operator - (const XTimeSpan& t1, const XTimeSpan& t2)
{
	XTimeSpan tmp(t1);
	tmp -= t2;
	return tmp;
}

XTimeSpan operator * (double d, const XTimeSpan& t)
{
	XTimeSpan tmp((double)t * d);
	return tmp;
}

XTimeSpan operator * (const XTimeSpan& t, double d)
{
	XTimeSpan tmp((double)t * d);
	return tmp;
}

XTimeSpan operator / (const XTimeSpan& t, double d)
{
	XTimeSpan tmp((double)t / d);
	return tmp;
}

}//namespace xbase
