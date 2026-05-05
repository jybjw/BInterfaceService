#ifndef __CSOFTKEY_H__
#define __CSOFTKEY_H__



#ifdef SOFTKEY_EXPORTS
#define SOFTKEY_API  __declspec(dllexport)
#else
#define SOFTKEY_API  __declspec(dllimport)
#endif


typedef void (*FunCB)(unsigned int imsg);

class SOFTKEY_API CSoftKey
{
public:
	static CSoftKey* GetInstance()
	{
		static CSoftKey __instance;
		return &__instance;
	}

	//检查设备是否插入
	bool Initialize();

	bool Unitialize();

	//普通算法
	bool KeyNormal();

	//读写存储
	bool KeyReadWrite();

	//增强算法一
	bool KeyEncstring();

	//增强算法二
	bool KeyEncstringNew();

	//事件回调
	void SetCBFun(FunCB cb);

private:
	CSoftKey(){}
	~CSoftKey(){}
};
#endif //__CSOFTKEY_H__