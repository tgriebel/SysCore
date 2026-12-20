#pragma once



#include <array>
#include <assert.h>
#include <atomic>
#include <cstdint>
#include <vector>

#include "common.h"

namespace SysCore
{
void TestBitArray();

class BitArray
{
private:

	static constexpr uint32_t BitsPerElement = 8 * sizeof( uint64_t );

	std::vector<uint64_t> bits;

public:

	BitArray( uint32_t reserveBits = 1024 )
	{
		bits.resize( ( reserveBits + BitsPerElement - 1 ) / BitsPerElement );
	}

	void			Reset();

	void			Set( const uint32_t element );

	void			Clear( const uint32_t element );

	[[nodiscard]]
	uint32_t		Count() const;

	[[nodiscard]]
	bool			AnySet() const;

	[[nodiscard]]
	bool			NoneSet() const;

	[[nodiscard]]
	uint32_t		Size() const;

	[[nodiscard]]
	bool			IsSet( const uint32_t element ) const;
};


template <uint32_t NumBits>
class AtomicBitArray
{
private:

	static constexpr uint32_t BitsPerElement = 8 * sizeof( uint64_t );
	static constexpr uint32_t BitFieldCount = ( NumBits + BitsPerElement - 1 ) / BitsPerElement;

	std::atomic< uint64_t > bits[ BitFieldCount ];

public:

	AtomicBitArray()
	{
		Reset();
	}

	AtomicBitArray( const AtomicBitArray& ) = delete;
	AtomicBitArray& operator=( const AtomicBitArray& ) = delete; // Thread-safety makes copying complex, don't bother

	void Reset()
	{
		for( uint32_t i = 0; i < BitFieldCount; ++i )
		{
			bits[ i ].store( 0, std::memory_order_relaxed );
		}
	}

	void Set( const uint32_t element )
	{
		assert( element < NumBits );

		const bitWord_t bitMask = ( bitWord_t( 1 ) << ( element % BitsPerElement ) );
		bits[ element / BitsPerElement ].fetch_or( bitMask, std::memory_order_relaxed );
	}

	void Clear( const uint32_t element )
	{
		assert( element < NumBits );

		const bitWord_t bitMask = ( bitWord_t( 1 ) << ( element % BitsPerElement ) );
		bits[ element / BitsPerElement ].fetch_and( ~bitMask, std::memory_order_relaxed );
	}

	[[nodiscard]]
	uint32_t Count() const
	{
		uint32_t count = 0;
		for ( uint32_t i = 0; i < BitFieldCount; ++i )
		{
			count += SysCore::Popcount( bits[ i ].load( std::memory_order_relaxed ) );
		}
		return count;
	}

	[[nodiscard]]
	bool AnySet() const
	{
		return ( NoneSet() == false );
	}

	[[nodiscard]]
	bool NoneSet() const
	{
		for ( uint32_t i = 0; i < BitFieldCount; ++i )
		{
			if ( bits[ i ].load( std::memory_order_relaxed ) != 0 ) {
				return false;
			}
		}
		return true;
	}

	[[nodiscard]]
	constexpr uint32_t Size() const
	{
		return NumBits;
	}

	[[nodiscard]]
	bool IsSet( const uint32_t element ) const
	{
		if ( element >= NumBits ) {
			return false;
		}
		const bitWord_t bitMask = ( bitWord_t( 1 ) << ( element % BitsPerElement ) );
		return ( bits[ element / BitsPerElement ].load( std::memory_order_relaxed ) & bitMask ) != 0;
	}
};
}
