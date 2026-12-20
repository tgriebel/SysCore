#pragma once
#include <mutex>

namespace SysCore
{

class Mutex
{
public:
	void Lock()
	{
		mutex.lock();
	}
	void Unlock()
	{
		mutex.unlock();
	}
private:
	std::mutex mutex;
};


class ScopedMutex
{
private:
	Mutex mutex;

public:
	ScopedMutex()
	{
		mutex.Lock();
	}


	~ScopedMutex()
	{
		mutex.Unlock();
	}

	ScopedMutex( const ScopedMutex& ) = delete;
	ScopedMutex& operator=( const ScopedMutex& ) = delete;
};

}
