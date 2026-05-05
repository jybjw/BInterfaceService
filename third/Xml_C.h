#ifndef Hyer_Xml_C_H
#define Hyer_Xml_C_H

#if WIN32

#if defined(Hyer_DLL_Export) && !defined(Hyer_C_Plus_Plus)
#define EXPORT_API  extern "C" __declspec(dllexport)
#elif !defined(Hyer_DLL_Export) && !defined(Hyer_C_Plus_Plus)
#define EXPORT_API  extern "C" __declspec(dllimport )

//#ifdef _DEBUG
//#pragma comment(lib,"XmlLib_1.0.0_MDd.lib")
//#else
//#pragma comment(lib,"XmlLib_1.0.0_Md.lib")
//#endif //_DEBUG

#else

#define EXPORT_API

#endif // Hyer_DLL_Export

#else

#define EXPORT_API

#endif // WIN32



typedef void*                       XmlNodePtr;


//--------------------------------------   回调函数申明   --------------------------------------
typedef void (* XML_LogCBFun)( int nXmlHandle, int nErrorCode, char *szMessage, void *pUser);

//--------------------------------------   调用接口申明   --------------------------------------

/******/
//功能： 开始初始化，返回一个句柄，该句柄用于后面的函数调用。
//参数： 无
//返回值：XML句柄 
/******/
EXPORT_API int XML_Initialize ();

/******/
//功能：释放句柄，在完成后，请一定要调用。
//参数：
//nXmlHandle：待释放的句柄。
//返回值：bool
/******/
EXPORT_API bool XML_Uninitialize(int nXmlHandle);

/******/
//功能：序列化XML，当组装XML的时候，第一步调用该函数。会生成默认的的“<?xml version="1.0" encoding="UTF-8"?>”
//参数：
//nXmlHandle：句柄。
//返回值：bool
/******/
EXPORT_API bool XML_Serialize (int nXmlHandle);

/******/
//功能：反序列化XML，当解析XML的时候，第一步调用该函数。
//参数：
//nXmlHandle：句柄
//szContent：待解析的文本。
//返回值：bool
/******/
EXPORT_API bool XML_UnSerialize (int nXmlHandle,char *szContent);

/******/
//功能：载入XML文件，并进行反序列化化操作。
//参数：
//nXmlHandle：句柄。
//szFileName：文件名。
//返回值：
/******/
EXPORT_API bool XML_LoadFile (int nXmlHandle,char *szFileName);

/******/
//功能：追加节点。
//参数：
//nXmlHandle：句柄。
//szNodeName：新节点的名字。
//szNodeValue：新节点值。
//pParentNode：父节点。
//返回值：成功时，节点指针；失败时，NULL。
/******/
EXPORT_API XmlNodePtr XML_AppendNode(int nXmlHandle, char * szNodeName, char * szNodeValue, XmlNodePtr pParentNode);

/******/
//功能：追加属性。
//参数：
//nXmlHandle：句柄。
//szAttributeName：新节点的名字。
//szAttributeValue：新节点值。
//pParentNode：父节点。
//返回值：bool
/******/
EXPORT_API bool XML_AppendAttribute (int nXmlHandle, char * szAttributeName, char * szAttributeValue, XmlNodePtr pParentNode);

/******/
//功能：在节点后插入节点。（注：pPositionNode，pPositionNode均不为空，且为兄弟节点。）
//参数：
//nXmlHandle：句柄。
//pPositionNode：插入位置节点。
//pInsertNode：待插入节点。
//返回值：bool
/******/
EXPORT_API bool XML_BackInsert (int nXmlHandle, XmlNodePtr pPositionNode, XmlNodePtr pInsertNode);

/******/
//功能：在节点前插入节点。（注：pPositionNode，pPositionNode均不为空，且为兄弟节点。）
//参数：
//nXmlHandle：句柄。
//pPositionNode：插入位置节点。
//pInsertNode：待插入节点。
//返回值：bool
/******/
EXPORT_API bool XML_FrontInsert (int nXmlHandle, XmlNodePtr pPositionNode, XmlNodePtr pInsertNode);

/******/
//功能：设置节点的值
//参数：
//nXmlHandle：句柄。
//pNode：待设置值的节点。
//szNodeValue：新节点值。
//返回值：bool
/******/
EXPORT_API bool XML_SetNodeValue(int nXmlHandle, XmlNodePtr pNode, char *szNodeValue);

/******/
//功能：设置节点属性，如果当前属性存在，则覆盖原始值，否则，创建一个新属性，并设置值。
//参数：
//nXmlHandle：句柄。
//pNode：待设置值的节点。
//szAttributeName：属性名。
//szAttributeValue：新属性值。
//返回值：bool
/******/
EXPORT_API bool XML_SetNodeAttribute(int nXmlHandle, XmlNodePtr pNode, char * szAttributeName, char * szAttributeValue);

/******/
//功能：设置节点属性，如果当前属性存在，则覆盖原始值，否则，创建一个新属性，并设置值。
//参数：
//nXmlHandle：句柄。
//pNode：待设置值的节点。
//szAttributeName：属性名。
//szAttributeValue：新属性值。
//返回值：bool
/******/
EXPORT_API bool XML_SetNodeAttributeByPtr(int nXmlHandle, void* attr, char * szAttributeName, char * szAttributeValue);

/******/
//功能：保存XML文件，可以先调用XML_SaveXML获取到XML文本，然后再调用本函数保存到文件中。
//参数：
//nXmlHandle：句柄。
//FileName：文件名。
//szrContent：xml文本。
//返回值：bool
/******/
EXPORT_API bool XML_SaveFile(int nXmlHandle, char * FileName, char * szrContent);

/******/
//功能：保存XML，当序列化，或修改后的XML后调用，获取新的XML文本。
//参数：
//nXmlHandle：句柄。
//返回值：xml文本指针。
/******/
EXPORT_API char *XML_SaveXML(int nXmlHandle);

/******/
//功能：获取根节点。这里是doc节点，非空的。
//参数：
//nXmlHandle：句柄。
//返回值：节点指针。
/******/
EXPORT_API XmlNodePtr XML_GetRoot(int nXmlHandle);

/******/
//功能：获取父节点。
//参数：
//nXmlHandle：句柄。
//pNode：当前节点。
//返回值：节点指针。
/******/
EXPORT_API XmlNodePtr XML_GetParent(int nXmlHandle, XmlNodePtr pNode);

/******/
//功能：获取当前节点的第一个子节点。
//参数：
//nXmlHandle：句柄。
//pNode：当前节点。
//返回值：节点指针。
/******/
EXPORT_API XmlNodePtr XML_GetChildren (int nXmlHandle, XmlNodePtr pParentNode);

/******/
//功能：获取下一个兄弟节点。
//参数：
//nXmlHandle：句柄。
//pNode：当前节点。
//返回值：节点指针。
/******/
EXPORT_API XmlNodePtr XML_NextSlibing (int nXmlHandle, XmlNodePtr pNode);

/******/
//功能：获取当前节点第一个属性。
//参数：
//nXmlHandle：句柄。
//pNode：当前节点。
//返回值：属性节点指针。
/******/
EXPORT_API void* XML_FirstAttribute (int nXmlHandle, XmlNodePtr pNode);


/******/
//功能：获取下一个节点。
//参数：
//nXmlHandle：句柄。
//pNode：当前节点。
//返回值：属性节点指针。
/******/
EXPORT_API void* XML_NextAttribute (int nXmlHandle, void * attr);

/******/
//功能：查找第一个为szNodeName的子节点。
//参数：
//nXmlHandle：句柄。
//szNodeName：节点名。
//pParentNode：父节点。
//返回值：节点指针。
/******/
EXPORT_API XmlNodePtr XML_FindFirstNode (int nXmlHandle, char * szNodeName, XmlNodePtr pParentNode);

/******/
//功能：获取节点名
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//返回值：节点名指针。
/******/
EXPORT_API char *XML_GetNodeName (int nXmlHandle, XmlNodePtr pNode);

/******/
//功能：获取节点值
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//返回值：节点值指针。
/******/
EXPORT_API char *XML_GetNodeValue (int nXmlHandle, XmlNodePtr pNode);

/******/
//功能：获取节点属性值
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//szAttributeName：属性名
//返回值：属性值指针。
/******/
EXPORT_API char *XML_GetNodeAttribute (int nXmlHandle, XmlNodePtr pNode, char *szAttributeName);

/******/
//功能：获取节点属性值
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//szAttributeName：属性名
//返回值：属性值指针。
/******/
EXPORT_API char *XML_GetAttributeName (int nXmlHandle, void* pAttr);


/******/
//功能：获取节点属性值
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//szAttributeName：属性名
//返回值：属性值指针。
/******/
EXPORT_API char *XML_GetAttributeValue (int nXmlHandle,  void* pAttr);

/******/
//功能：删除节点。
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//返回值：bool
/******/
EXPORT_API bool XML_RemoveNode (int nXmlHandle, XmlNodePtr pNode);

/******/
//功能：删除节点属性
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//szAttributeName：属性名
//返回值：bool
/******/
EXPORT_API bool XML_RemoveNodeAttribute (int nXmlHandle, XmlNodePtr pNode, char * szAttributeName);

/******/
//功能：设置节点注释。（注：注释为其前一个兄弟节点。）
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//szCommentary：注释文本
//返回值：bool
/******/
EXPORT_API bool XML_SetNodeCommentary (int nXmlHandle, XmlNodePtr pNode, char *szCommentary);

/******/
//功能：获取节点注释。
//参数：
//nXmlHandle：句柄。
//pNode：节点。
//返回值：注释文本指针。
/******/
EXPORT_API char *XML_GetNodeCommentary (int nXmlHandle, XmlNodePtr pNode);

/******/
//功能：设置日志回调函数
//参数：
//nXmlHandle：句柄。
//pFunction：回调函数指针。
//pUser：用户数据。
//返回值：bool
/******/
EXPORT_API bool XML_SetLogCallback(int nXmlHandle, XML_LogCBFun pFunction, void *pUser);


#endif//Hyer_Xml_C_H