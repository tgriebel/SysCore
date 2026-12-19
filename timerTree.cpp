#include "timerTree.h"
#include "common.h"

#include <assert.h>
#include <cstring>

namespace SysCore
{

TimerTree::TimerTree( const timerPrecision_t precision, const double averageSmoothing )
{
	m_root.label = "Root";
	m_current = &m_root;
	m_precision = precision;
	m_averageSmoothing = averageSmoothing;
}


uint64_t TimerTree::HashChildId( const uint64_t parentId, const std::string& label )
{
	std::vector<uint8_t> buffer( sizeof( uint64_t ) + label.size() );
	memcpy( buffer.data(), &parentId, sizeof( uint64_t ) );
	memcpy( buffer.data() + sizeof( uint64_t ), label.data(), label.size() );
	return Hash( buffer.data(), buffer.size() );
}


timerPrecision_t TimerTree::GetPrecision() const
{
	return m_precision;
}


void TimerTree::Push( const std::string& label )
{
	for ( auto& child : m_current->children )
	{
		if ( child->label == label )
		{
			m_current = child.get();
			return;
		}
	}

	auto child = std::make_unique< Node >();
	child->label = label;
	child->parent = m_current;
	child->id = HashChildId( m_current->id, label );

	Node* childPtr = child.get();
	m_current->children.push_back( std::move( child ) );
	m_current = childPtr;
}


void TimerTree::Pop( const uint64_t elapsedTime )
{
	assert( m_current != &m_root && "Pop() called without paired Push()." );

	m_current->accumulatedElapsed += elapsedTime;
	m_current = m_current->parent;
}


void TimerTree::Snapshot( Node& node ) const
{
	node.totalElapsedInclusive = node.accumulatedElapsed;

	uint64_t childTotal = 0;
	for ( auto& child : node.children )
	{
		Snapshot( *child );
		childTotal += child->totalElapsedInclusive;
	}

	// Timers have small overhead. This prevents negative values for small timers
	node.totalElapsedExclusive = ( childTotal < node.totalElapsedInclusive ) ? ( node.totalElapsedInclusive - childTotal ) : 0;

	// Exponential moving average
	node.averageElapsedInclusive += ( (double)node.totalElapsedInclusive - node.averageElapsedInclusive ) * m_averageSmoothing;
	node.averageElapsedExclusive += ( (double)node.totalElapsedExclusive - node.averageElapsedExclusive ) * m_averageSmoothing;
}


void TimerTree::Reset( Node& node )
{
	node.accumulatedElapsed = 0;

	for ( auto& child : node.children ) {
		Reset( *child );
	}
}


void TimerTree::Begin()
{
	Reset( m_root );
}


void TimerTree::End()
{
	assert( m_current == &m_root && "End() called while scopes are still open" );
	Snapshot( m_root );
}


const TimerTree::Node* TimerTree::GetRoot() const
{
	return &m_root;
}

}
