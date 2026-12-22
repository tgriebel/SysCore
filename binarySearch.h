#pragma once
#include <cstdint>

// Generic binary search using a callback and template

template<typename T, typename Key, typename KeyOf>

bool BinarySearch( const T* data, const uint32_t count, const Key& key, uint32_t& outIndex, KeyOf keyOf )
{
	uint32_t lo = 0;
	uint32_t hi = count;

	while( lo < hi )
	{
		const uint32_t mid = lo + ( ( hi - lo ) / 2 );

		if( keyOf( data[ mid ] ) < key )
		{
			lo = mid + 1;
		}
		else
		{
			hi = mid;
		}
	}

	outIndex = lo;
	return ( lo < count ) && ( keyOf( data[ lo ] ) == key );
}
