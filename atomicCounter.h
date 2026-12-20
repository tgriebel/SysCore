#pragma once

#include <atomic>

namespace SysCore
{

class AtomicCounter
{
private:
	std::atomic<int32_t> m_value;

public:

	AtomicCounter( const int32_t initialValue = 0 )
	{
		m_value = initialValue;
	}


	inline int32_t Increment()
	{
		// fetch_add return the previous value
		return ( m_value.fetch_add( 1, std::memory_order_relaxed ) + 1 );
	}


	inline int32_t Decrement()
	{
		// fetch_sub return the previous value
		return ( m_value.fetch_sub( 1, std::memory_order_relaxed ) - 1 );
	}


	[[nodiscard]]
	inline int32_t Get() const
	{
		return m_value;
	}
};

}
