#include "timerTree.h"

#include <assert.h>

namespace SysCore
{

TimerTree::TimerTree( const timerPrecision_t precision )
{
	m_root.label = "Root";
	m_current = &m_root;
	m_precision = precision;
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


void TimerTree::Snapshot( Node& node )
{
	node.totalElapsedInclusive = node.accumulatedElapsed;

	uint64_t childTotal = 0;
	for ( auto& child : node.children ) {
		Snapshot( *child );
		childTotal += child->totalElapsedInclusive;
	}

	// Timers have small overhead. This prevents negative values for small timers
	node.totalElapsedExclusive = ( childTotal < node.totalElapsedInclusive ) ? ( node.totalElapsedInclusive - childTotal ) : 0;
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
