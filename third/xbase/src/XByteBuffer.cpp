#include <string.h>
#include "XByteBuffer.h"

namespace xbase {

XByteBuffer::XByteBuffer(int capacity)
    : m_capacity(capacity)
    , m_position(0)
    , m_limit(capacity)
    , m_bManager(true)
{
    assert(capacity > 0);

    m_buffer = new BYTE[capacity];

    assert(m_buffer);

    memset(m_buffer, 0, capacity);
}

XByteBuffer::XByteBuffer(BYTE* buffer, int len, int offset, bool bManager)
    : m_capacity(len)
    , m_position(offset)
    , m_limit(len)
    , m_bManager(bManager)
    , m_buffer(buffer)
{
    assert(len > 0);
    assert(NULL != buffer);
    assert(offset >= 0 && offset <= len);
}

XByteBuffer::~XByteBuffer()
{
    if((NULL != m_buffer) && (m_bManager))
    {
        delete[] m_buffer;
        m_buffer = NULL;
    }
}

XByteBuffer& XByteBuffer::put(BYTE b)
{
    assert(remaining() > 0);

    m_buffer[m_position++] = b;

    return *this;
}

XByteBuffer& XByteBuffer::put(int index, BYTE b)
{
    checkIndexValid(index);

    m_buffer[index] = b;

    return *this;
}

XByteBuffer& XByteBuffer::put(const BYTE* buf, int len)
{
    assert(buf);
    assert(len >= 0);
    assert(remaining() >= len);

    memcpy(getBuffer(), buf, len);

    m_position += len;

    return *this;
}

XByteBuffer& XByteBuffer::put(XByteBuffer& other)
{
    assert(this != &other);

    int rem = other.remaining();

    if (rem > 0)
    {
        put(other.getBuffer(), rem);

        other.position(other.position() + rem);
    }

    return *this;
}

XByteBuffer& XByteBuffer::put(XByteBuffer& other, int len)
{
    assert(this != &other);

    int orem = other.remaining();

    assert(orem >= len);

    put(other.getBuffer(), len);

    other.position(other.position() + len);

    return *this;
}

BYTE& XByteBuffer::operator[](int index)
{
    checkIndexValid(index);

    return m_buffer[index];
}

BYTE XByteBuffer::operator[](int index) const
{
    checkIndexValid(index);

    return m_buffer[index];
}

BYTE XByteBuffer::get()
{
    assert(remaining() > 0);

    return m_buffer[m_position++];
}

BYTE XByteBuffer::get(int index)
{
    checkIndexValid(index);

    return m_buffer[m_position];
}

int XByteBuffer::get(BYTE* dst, int len)
{
    return get(dst, 0, len);
}

int XByteBuffer::get(BYTE* dst, int offset, int len)
{
    assert(dst);

    if (len == 0)
        return 0;

    int rem = remaining();

    assert(rem > 0);

    if (len < 0)
    {
        len = rem;
    }
    else
    {
        assert(len <= rem);
    }

    dst += offset;
    memcpy(dst, getBuffer(), len);

    m_position += len;
    m_buffer += len;

    return len;
}

int XByteBuffer::get(XByteBuffer& dst, int len)
{
    assert(len >= 0);
    assert(len <= remaining());
    assert(dst.remaining() <= len);

    int n = get(dst.getBuffer(), len);

    dst.position(dst.position() + n);

    return n;
}

int XByteBuffer::get(XByteBuffer& dst)
{
    assert(dst.remaining() >= remaining());

    return get(dst, remaining());
}

BYTE* XByteBuffer::getBuffer()
{
	assert(remaining());

	return m_buffer + m_position;
}

BYTE* XByteBuffer::getBuffer() const
{
    assert(remaining());

    return m_buffer + m_position;
}

XByteBuffer& XByteBuffer::flip()
{
    m_limit = m_position;
    m_position = 0;

    return *this;
}

void XByteBuffer::snap()
{
	if(m_position == 0 || m_limit < m_position)
		return;
	if(m_limit > m_position)
	{
		memmove(m_buffer, m_buffer + m_position, m_position);
	}
	m_position = 0;
	m_limit -= m_position;
}

} // namespace common
