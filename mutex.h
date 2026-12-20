#pragma once
#include <mutex>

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
public:
	ScopedMutex( Mutex& m ) : mutex( m )
	{
		mutex.Lock();
	}


	~ScopedMutex()
	{
		mutex.Unlock();
	}

	ScopedMutex( const ScopedMutex& ) = delete;
	ScopedMutex& operator=( const ScopedMutex& ) = delete;

private:
	Mutex& mutex;
};
