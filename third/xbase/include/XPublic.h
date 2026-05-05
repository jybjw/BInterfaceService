// 2008-06-05
// XLog.h
// 
// 一些公用的定义

#ifndef _X_PUBLIC_H_
#define _X_PUBLIC_H_

namespace xbase {

#define X_PROCESS_ERROR(Condition) \
	do  \
	{   \
		if (!(Condition))   \
			goto Exit0;     \
	} while (false)


#define X_PROCESS_SUCCESS(Condition) \
	do  \
	{   \
		if (Condition)      \
			goto Exit1;     \
	} while (false)



#define X_PROCESS_ERROR_RET(Condition, Code) \
	do  \
	{   \
		if (!(Condition))       \
		{                       \
			nResult = Code;     \
			goto Exit0;         \
		}                       \
	} while (false)

#define X_COM_PROCESS_ERROR(Condition) \
	do  \
	{   \
		if (FAILED(Condition))  \
			goto Exit0;         \
	} while (false)


#define X_COM_PROCESS_SUCCESS(Condition)   \
	do  \
	{   \
		if (SUCCEEDED(Condition))   \
			goto Exit1;             \
	} while (false)

#define X_COM_PROCESS_ERROR_RET(Condition, Code) \
	do  \
	{   \
		if (FAILED(Condition))       \
		{                       \
			hrResult = Code;     \
			goto Exit0;         \
		}                       \
	} while (false)

#define X_COM_RELEASE(pInterface) \
	do  \
	{   \
		if (pInterface)                 \
		{                               \
			(pInterface)->Release();    \
			(pInterface) = NULL;        \
		}                               \
	} while (false)


#define X_DELETE_ARRAY(pArray)     \
	do  \
	{   \
		if (pArray)                 \
		{                           \
			delete [](pArray);      \
			(pArray) = NULL;        \
		}                           \
	} while (false)


#define X_DELETE(p)    \
	do  \
	{   \
		if (p)              \
		{                   \
			delete (p);     \
			(p) = NULL;     \
		}                   \
	} while (false)

#define X_ASSERT_EXIT(Condition) \
	do  \
	{   \
		assert(Condition);  \
		if (!(Condition))   \
			goto Exit0;     \
	} while (false)

} // namespace xbase

#endif//_X_PUBLIC_H_
