#pragma once

#include <string>
#include <vector>
#include <memory>
#include "timer.h"

namespace SysCore
{

class TimerTree
{
public:
	struct Node
	{
		std::string								label;
		uint64_t								id						= 0;	// Hash of the label path from root -- unique per call stack, computed once in Push()
		uint64_t								totalElapsedInclusive	= 0;	// Total inclusive of children nodes
		uint64_t								totalElapsedExclusive	= 0;	// Total time exclusive of children nodes
		double									averageElapsedInclusive	= 0.0;	// Exponential moving average of totalElapsedInclusive
		double									averageElapsedExclusive	= 0.0;	// Exponential moving average of totalElapsedExclusive
		uint64_t								accumulatedElapsed		= 0;
		Node*									parent = nullptr;
		std::vector< std::unique_ptr< Node > >	children;
	};

	TimerTree( const timerPrecision_t precision = timerPrecision_t::MICROSECOND, const double averageSmoothing = 0.1 );

	void			Begin();
	void			End();
	void			Push( const std::string& label );
	void			Pop( const uint64_t elapsedTime );

	[[nodiscard]]
	const Node*		GetRoot() const;

	[[nodiscard]]
	timerPrecision_t GetPrecision() const;

private:
	void			Snapshot( Node& node ) const;
	static void		Reset( Node& node );
	static uint64_t	HashChildId( const uint64_t parentId, const std::string& label );

	Node				m_root;
	Node*				m_current;
	timerPrecision_t	m_precision;
	double				m_averageSmoothing;
};


class ScopedTreeTimer
{
private:
	Timer		m_timer;
	TimerTree&	m_tree;

public:
	ScopedTreeTimer( TimerTree& tree, std::string label ) :
		m_timer( std::move( label ), tree.GetPrecision() ),
		m_tree( tree )
	{
		m_tree.Push( m_timer.GetLabel() );
	}

	~ScopedTreeTimer()
	{
		m_timer.Stop();
		m_tree.Pop( m_timer.GetElapsed() );
	}
};

}

#define SCOPED_TREE_TIMER( tree, label ) SysCore::ScopedTreeTimer scopedTreeTimer_##label( tree, #label );
