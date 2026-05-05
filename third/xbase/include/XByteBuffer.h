#ifndef __X_BYTEBUFFER_H__
#define __X_BYTEBUFFER_H__

/////////////////////////////////////////////////////////////////
// includes
//
#include <assert.h>
#include "XDefine.h"


/////////////////////////////////////////////////////////////////
// class XByteBuffer
//
namespace xbase {

class XByteBuffer
{
public:
    XByteBuffer(int capacity = 32);

    XByteBuffer(BYTE* buffer, int len, int offset = 0, bool bManager = false);

    virtual ~XByteBuffer();

    int remaining() const;

    XByteBuffer& clear();

    XByteBuffer& put(BYTE b);

    XByteBuffer& put(int index, BYTE b);

    XByteBuffer& put(const BYTE* buf, int len);

    XByteBuffer& put(XByteBuffer& other);

    XByteBuffer& put(XByteBuffer& other, int len);

    BYTE& operator [](int index);

    BYTE operator [](int index) const;

    BYTE get();

    BYTE get(int index);

    int get(BYTE* dst, int len);

    int get(BYTE* dst, int offset, int len);

    int get(XByteBuffer& dst, int len);

    int get(XByteBuffer& dst);

	BYTE* getBuffer();

    BYTE* getBuffer() const;

    XByteBuffer& flip();

    int position() const;

    XByteBuffer& position(int pos);

    int limit() const;

    XByteBuffer& limit(int limit);

    int capacity() const;
	
	//把m_position之前数据丢弃
	void snap();
    
private:
    void checkIndexValid(int indx) const;
    
private:
    int m_capacity;
    
    int m_position;
    
    int m_limit;
    
    bool m_bManager;
    
    BYTE* m_buffer;
};

inline XByteBuffer& XByteBuffer::clear()
{
    m_position = 0;
    m_limit = m_capacity;

    return *this;
}

inline int XByteBuffer::remaining() const
{
    return m_limit - m_position;
}

inline void XByteBuffer::checkIndexValid(int index) const
{
    assert(index >= 0 && index < m_limit);
}

inline int XByteBuffer::position() const
{
    return m_position;
}

inline XByteBuffer& XByteBuffer::position(int pos)
{
    assert(pos >= 0 && pos <= m_limit);

    m_position = pos;

    return *this;
}

inline int XByteBuffer::limit() const
{
    return m_limit;
}

inline XByteBuffer& XByteBuffer::limit(int limit)
{
    assert(limit >= 0 && limit <= m_capacity);

    m_limit = limit;

    if (m_position > m_limit)
    {
        m_position = m_limit;
    }

    return *this;
}

inline int XByteBuffer::capacity() const
{
    return m_capacity;
}

} // namespace common

#endif // __MEGA_BYTEBUFFER_H__
