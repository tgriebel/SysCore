#pragma once

#include <atomic>

namespace SysCore
{

class AtomicCounter
{
private:
	std::atomic<int32_t> value;

public:

	AtomicCounter( const int32_t initialValue = 0 )
	{
		value = initialValue;
	}


	inline int32_t Increment()
	{
		// fetch_add return the previous value
		return ( value.fetch_add( 1, std::memory_order_relaxed ) + 1 );
	}


	inline int32_t Decrement()
	{
		// fetch_sub return the previous value
		return ( value.fetch_sub( 1, std::memory_order_relaxed ) - 1 );
	}


	[[nodiscard]]
	int32_t Get()
	{
		return value;
	}
};

}
