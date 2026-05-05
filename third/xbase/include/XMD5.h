/********************************************************************
created:	2007-08-01 20:36
filename:	XMD5.h
author:		
	
purpose:	MD5支持类
*********************************************************************/

#pragma once

#ifndef _X_MD5_H_
#define _X_MD5_H_

#include "XDefine.h"

namespace xbase {

////////////////////////////////////////////////////////////////////////////////
// XMD5
////////////////////////////////////////////////////////////////////////////////
class XBASE_API XMD5
{
public:
	XMD5();

	void Init(void);

	void Update(const BYTE *input, uint32 inputLen);

	void Final(BYTE (&digest)[16]);

private:
	void _Transform(const BYTE *block);

	void _Encode(BYTE *output, const uint32 *input, uint32 inputLen);

	void _Decode(uint32 *output, const BYTE *input, uint32 inputLen);

private:
	uint32 m_count[2];
	uint32 m_state[4];
	BYTE m_buffer[64];
};

// 生成MD5
XBASE_API string X_MakeMD5_upper(const string &strSrc);

XBASE_API string X_MakeMD5_lower(const string &strSrc);

} // namespace xbase

using namespace xbase;

#endif//_X_MD5_H_
