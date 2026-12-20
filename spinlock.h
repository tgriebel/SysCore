#pragma once
#include <atomic>

namespace SysCore
{

class SpinLock
{
private:
	std::atomic<bool> lock;

public:

	SpinLock()
	{
		lock.store( false );
	}

	void Lock()
	{
		bool expected = false;
		// Try to change the lock from `false` to `true`
		while( lock.compare_exchange_strong( expected, true ) == false )
		{
			// `expected` is written to even on failure meaning that `lock` was `true` so `true` is written to `expected`
			// Failing to reset to `false` means that the next loop iteration will think it owns the lock now
			expected = false;
		}
	}


	void Unlock()
	{
		lock.store( false );
	}
};

}
