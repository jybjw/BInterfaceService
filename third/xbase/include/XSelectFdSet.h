#pragma once

#include <assert.h>
#include <time.h>
#ifndef WIN32
	#include <sys/uio.h>
	#include <sys/select.h>
#endif

#include "XDefine.h"

typedef unsigned int SocketHandle;



class SelectFdSet
{
public:
	SelectFdSet() : size(0), numReady(0)
	{
		FD_ZERO(&read);
		FD_ZERO(&write);
		FD_ZERO(&except);
	}

	int select(struct timeval& tv)
	{
		return numReady = ::select(size, &read, &write, &except, &tv);
	}

	int selectMilliSeconds(unsigned long ms)
	{
		struct timeval tv;
		tv.tv_sec = (ms/1000);
		tv.tv_usec = (ms%1000)*1000;
		return select(tv);
	}

	bool readyToRead(SocketHandle fd)
	{
		return (FD_ISSET(fd, &read) != 0);
	}

	bool readyToWrite(SocketHandle fd)
	{
		return (FD_ISSET(fd, &write) != 0);
	}

	bool hasException(SocketHandle fd)
	{
		return (FD_ISSET(fd,&except) != 0);
	}

	void setRead(SocketHandle fd)
	{
		assert( FD_SETSIZE >= 8 );
		//assert(read.fd_count < FD_SETSIZE); // Ensure there is room to add new FD
		FD_SET(fd, &read);
		size = ( int(fd+1) > size) ? int(fd+1) : size;
	}

	void setWrite(SocketHandle fd)
	{
		//assert(write.fd_count < FD_SETSIZE); // Ensure there is room to add new FD
		FD_SET(fd, &write);
		size = ( int(fd+1) > size) ? int(fd+1) : size;
	}

	void setExcept(SocketHandle fd)
	{
		//assert(except.fd_count < FD_SETSIZE); // Ensure there is room to add new FD
		FD_SET(fd,&except);
		size = ( int(fd+1) > size) ? int(fd+1) : size;
	}

	void clear(SocketHandle fd)
	{
		FD_CLR(fd, &read);
		FD_CLR(fd, &write);
		FD_CLR(fd, &except);
	}

	void reset()
	{
		size = 0;
		numReady = 0;
		FD_ZERO(&read);
		FD_ZERO(&write);
		FD_ZERO(&except);
	}

	// Make this stuff public for async dns/ares to use
	fd_set read;
	fd_set write;
	fd_set except;
	int size;
	int numReady;  // set after each select call
};