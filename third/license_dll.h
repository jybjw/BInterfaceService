#ifndef LICENSE_DLL_H
#define LICENSE_DLL_H

#ifdef LICENSE_DLL_EXPORTS
#define LICENSE_DECL __declspec(dllexport)
#else
#define LICENSE_DECL __declspec(dllimport)
#endif

#ifdef __cplusplus
#define LICENSE_API		extern "C" LICENSE_DECL
#else
#define LICENSE_API		LICENSE_DECL
#endif

#include <string.h>

/*
@brief: 生产key0文件
@param: 
@return:是否成功
*/
LICENSE_API bool GenerateKey0(char* szKeyPath, int nKeyPathLen, const char* dirPath=NULL);

/*
@brief: 验证key1文件合法性
@param:
@return:返回错误码
*/
LICENSE_API bool VerifyKey1(const char* key1Path);

#endif	//LICENSE_API_H
