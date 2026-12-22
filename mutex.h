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


// Need to pass in Mutex so it's thread-shared
class ScopedLock
{
private:
	Mutex& mutex;

public:
	explicit ScopedLock( Mutex& m ) : mutex( m )
	{
		mutex.Lock();
	}

	~ScopedLock()
	{
		mutex.Unlock();
	}

	ScopedLock( const ScopedLock& ) = delete;
	ScopedLock& operator=( const ScopedLock& ) = delete;
};

}
