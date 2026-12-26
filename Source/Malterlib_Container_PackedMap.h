// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

#include <Mib/Core/Core>
#include <Mib/Bit/Bit>
#include <Mib/Storage/Optional>

#include "Malterlib_Container_PackedMap_Options.h"
#include "Malterlib_Container_PackedMap_Iterator.h"

namespace NMib::NContainer
{
	// Result type for insert operations
	template <typename t_CKey, typename t_CValue>
	struct TCPackedMapResult
	{
		mark_nodebug constexpr inline_small bool f_WasCreated() const noexcept;
		mark_nodebug constexpr inline_small t_CKey const &f_Key() const noexcept;
		mark_nodebug constexpr inline_small t_CValue &f_Value() noexcept;
		mark_nodebug constexpr inline_small t_CValue const &f_Value() const noexcept;
		mark_nodebug constexpr inline_small operator t_CValue & () noexcept;
		mark_nodebug constexpr inline_small t_CValue &f_GetResult() noexcept;
		mark_nodebug constexpr inline_small t_CValue &operator * () noexcept;

		t_CKey const &m_Key;
		t_CValue &m_Value;
		bool m_bInserted;
	};

	// Reference wrapper for key-value pair access
	template <typename t_CKey, typename t_CValue>
	struct TCPackedMapRef
	{
		mark_nodebug constexpr inline_small t_CKey const &f_Key() const noexcept;
		mark_nodebug constexpr inline_small t_CValue &f_Value() noexcept;
		mark_nodebug constexpr inline_small t_CValue const &f_Value() const noexcept;

		// Implicit conversion to value for convenience
		mark_nodebug constexpr inline_small operator t_CValue & () noexcept;
		mark_nodebug constexpr inline_small operator t_CValue const & () const noexcept;

		t_CKey const &m_Key;
		t_CValue &m_Value;
	};

	// Forward declaration
	template <typename t_CKey, typename t_CValue, typename t_CCompare = NMib::CSort_Default, typename t_CAllocator = NMib::NMemory::CAllocator_Heap, CPackedMapOptions t_Options = {}>
	struct TCPackedMap;

	// Main TCPackedMap class
	template <typename t_CKey, typename t_CValue, typename t_CCompare, typename t_CAllocator, CPackedMapOptions t_Options>
	struct TCPackedMap
	{
		static_assert
			(
				requires
				{
					t_CAllocator::mc_CanBeStatic;
				}
				, "The allocator has to say whether its memory can lie inside it"
			)
		;

		using CKey = t_CKey;
		using CValue = t_CValue;
		using CRef = TCPackedMapRef<t_CKey, t_CValue>;

		static_assert(noexcept(fg_GetType<t_CCompare const &>()(fg_GetType<t_CKey const &>(), fg_GetType<t_CKey const &>())), "TCPackedMap requires key comparisons to be noexcept");

		using CIterator = TCPackedMapIterator<TCPackedMap, false, false>;
		using CIteratorConst = TCPackedMapIterator<TCPackedMap, true, false>;
		using CIteratorReverse = TCPackedMapIterator<TCPackedMap, false, true>;
		using CIteratorReverseConst = TCPackedMapIterator<TCPackedMap, true, true>;

		using CKeyIterator = TCPackedMapKeyIterator<TCPackedMap, false, false>;
		using CKeyIteratorConst = TCPackedMapKeyIterator<TCPackedMap, true, false>;
		using CKeyIteratorReverse = TCPackedMapKeyIterator<TCPackedMap, false, true>;
		using CKeyIteratorReverseConst = TCPackedMapKeyIterator<TCPackedMap, true, true>;

		using CKeyValueIterator = TCPackedMapKeyValueIterator<TCPackedMap, false, false>;
		using CKeyValueIteratorConst = TCPackedMapKeyValueIterator<TCPackedMap, true, false>;
		using CKeyValueIteratorReverse = TCPackedMapKeyValueIterator<TCPackedMap, false, true>;
		using CKeyValueIteratorReverseConst = TCPackedMapKeyValueIterator<TCPackedMap, true, true>;

		struct CFormatOptions
		{
			bool m_bSingleLine = false;
			bool m_bBrackets = true;
		};

		struct CStats
		{
			static constexpr umint mc_nRebalanceLevelHistSize = 32;

			umint m_nElementMoves = 0;
			umint m_nShiftMoves = 0;
			umint m_nRebalanceMoves = 0;
			umint m_nResizeMoves = 0;
			umint m_nRebalances = 0;
			umint m_nResizes = 0;
			umint m_nRebalanceWindowElements = 0;
			umint m_nRebalanceWindowSegments = 0;
			umint m_nRebalanceWindowMaxSegments = 0;
			umint m_nEvenRedistributes = 0;
			umint m_nAdaptiveRedistributes = 0;
			umint m_nMarkedIntervals = 0;
			umint m_nMarkedIntervalElements = 0;
			umint m_nMarkedSegments = 0;
			umint m_nAdaptiveTwoElementIntervals = 0;
			umint m_nAdaptiveWholeSegmentIntervals = 0;
			umint m_nAdaptiveBackwardRunLengthTriggered = 0;
			umint m_nAdaptiveForwardRunLengthTriggered = 0;
			umint m_nAdaptiveTwoElementIntervalFailures = 0;
			umint m_nAdaptiveSplitNoIntervals = 0;
			umint m_nAdaptiveSplitTooBig = 0;
			umint m_nAdaptiveWindows = 0;
			umint m_nAdaptiveWindowsWithTimestamps = 0;
			umint m_nAdaptiveTotalTimestamps = 0;
			umint m_nAdaptiveSegmentsWithTimestamps = 0;
			umint m_nAdaptiveSegmentsAnyAbovePercentile = 0;
			umint m_nAdaptiveSegmentsHalfAbovePercentile = 0;
			umint m_nAdaptiveSegmentsThreeQuarterAbovePercentile = 0;
			umint m_nAdaptiveHotSegments = 0;
			umint m_nAdaptivePercentileIsMax = 0;
			umint m_nDetectorRemapWindows = 0;
			umint m_nDetectorRemapSegments = 0;
			umint m_nDetectorRemapOverlapChecks = 0;
			umint m_nDetectorRemapTransfers = 0;
			umint m_nRebalanceHeapAllocs = 0;
			umint m_nRebalanceStackAllocs = 0;
			umint m_nRebalanceInsertTriggers = 0;
			umint m_nRebalanceDeleteTriggers = 0;
			umint m_nRebalanceChosenLevelSum = 0;
			umint m_nRebalanceFirstViolationLevelSum = 0;
			umint m_RebalanceChosenLevelHist[mc_nRebalanceLevelHistSize] = {};
			umint m_RebalanceFirstViolationLevelHist[mc_nRebalanceLevelHistSize] = {};
		};

		// Key accessor helpers
		struct CKeys
		{
			constexpr CKeys(TCPackedMap &_Map) noexcept;

			constexpr CKeyIterator f_GetIterator() noexcept;
			constexpr CKeyIteratorReverse f_GetIteratorReverse() noexcept;

			template <typename tf_CKey>
			constexpr CKeyIterator f_GetIterator(tf_CKey &&_Key) noexcept;

		protected:
			TCPackedMap &mp_Map;
		};

		struct CKeysConst
		{
			constexpr CKeysConst(DMibKeepsArgument TCPackedMap const &_Map) noexcept;

			constexpr CKeyIteratorConst f_GetIterator() const noexcept;
			constexpr CKeyIteratorReverseConst f_GetIteratorReverse() const noexcept;

			template <typename tf_CKey>
			constexpr CKeyIteratorConst f_GetIterator(tf_CKey &&_Key) const noexcept;

		private:
			TCPackedMap const &mp_Map;
		};

		struct CEntries
		{
			constexpr CEntries(TCPackedMap &_Map) noexcept;

			constexpr CKeyValueIterator f_GetIterator() noexcept;
			constexpr CKeyValueIteratorReverse f_GetIteratorReverse() noexcept;

			template <typename tf_CKey>
			constexpr CKeyValueIterator f_GetIterator(tf_CKey &&_Key) noexcept;

		protected:
			TCPackedMap &mp_Map;
		};

		struct CEntriesConst
		{
			constexpr CEntriesConst(DMibKeepsArgument TCPackedMap const &_Map) noexcept;

			constexpr CKeyValueIteratorConst f_GetIterator() const noexcept;
			constexpr CKeyValueIteratorReverseConst f_GetIteratorReverse() const noexcept;

			template <typename tf_CKey>
			constexpr CKeyValueIteratorConst f_GetIterator(tf_CKey &&_Key) const noexcept;

		private:
			TCPackedMap const &mp_Map;
		};

		constexpr TCPackedMap() noexcept;
		// An allocator that can be static keeps an element inside itself, which can't be taken over: the converting forms move the elements
		constexpr TCPackedMap(TCPackedMap &&_Other) noexcept(NTraits::cIsNothrowMoveConstructible<t_CAllocator> && NTraits::cIsNothrowMoveConstructible<t_CCompare>)
			requires (!t_CAllocator::mc_CanBeStatic)
		;
		constexpr TCPackedMap(TCPackedMap const &_Other);
		constexpr ~TCPackedMap();

		template <typename ...tfp_CParams>
		constexpr TCPackedMap(CAllocatorConstructTag const &_Tag, tfp_CParams && ...p_Params);

		template <typename ...tfp_CParams>
		constexpr TCPackedMap(CCompareConstructTag const &_Tag, tfp_CParams && ...p_Params);

		template <typename ...tfp_CAllocatorParams, typename ...tfp_CCompareParams>
		constexpr TCPackedMap
			(
				CAllocatorConstructTag &&_AllocatorTag
				, CCompareConstructTag &&_CompareTag
				, TCConstruct<void, tfp_CAllocatorParams...> &&_ConstructAllocator
				, TCConstruct<void, tfp_CCompareParams...> &&_ConstructCompare
			)
		;

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator, CPackedMapOptions tf_Options>
		constexpr TCPackedMap(TCPackedMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator, tf_Options> const &_Other);

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator, CPackedMapOptions tf_Options>
		constexpr TCPackedMap(TCPackedMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator, tf_Options> &&_Other);

		constexpr TCPackedMap &operator = (TCPackedMap const &_Other);
		constexpr TCPackedMap &operator = (TCPackedMap &&_Other)
			requires (!t_CAllocator::mc_CanBeStatic)
		;

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator, CPackedMapOptions tf_Options>
		constexpr TCPackedMap &operator = (TCPackedMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator, tf_Options> const &_Other);

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator, CPackedMapOptions tf_Options>
		constexpr TCPackedMap &operator = (TCPackedMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator, tf_Options> &&_Other);

		constexpr void f_Clear(bool _bKeepBacking = false);
		constexpr umint f_GetLen() const noexcept;
		constexpr umint f_GetCapacity() const noexcept;
		constexpr bool f_IsEmpty() const noexcept;

		// Exception safety for insertion is limited:
		// if key/value construction, element moves, or rebalancing done as part of insertion throws,
		// the only guarantee is that no undefined behavior occurs and no memory leaks occur.
		// After such an exception the map must be considered invalid until it is destroyed or cleared.
		template <typename tf_CKey, typename ...tfp_CParam>
		constexpr TCPackedMapResult<t_CKey, t_CValue> f_Insert(tf_CKey &&_Key, tfp_CParam && ...p_Params);

		// Bulk load (expects sorted unique keys)
		// _fInsert is called with a functor: _fInsert([](auto &&_Key, auto &&_Value) { ... })
		// The caller invokes the functor exactly _Count times with key-value pairs
		// The map must not be accessed from within the populate functor.
		template <typename tf_FPopulate>
		constexpr void f_BulkLoad(umint _Count, DMibRunsGivenFunctionInPlace tf_FPopulate &&_fPopulate);

		// Bulk insert (expects sorted unique keys, may be non-empty)
		// Same interface as f_BulkLoad: _fPopulate receives an insert functor
		// The map must not be accessed from within the populate functor.
		// Same exception-safety guarantee as f_Insert().
		template <typename tf_FPopulate>
		constexpr void f_BulkInsert(umint _Count, DMibRunsGivenFunctionInPlace tf_FPopulate &&_fPopulate);

		// Find operations
		template <typename tf_CKey>
		constexpr bool f_Exists(tf_CKey &&_Key) const noexcept;

		template <typename tf_CKey>
		DMibReturnsPart() constexpr t_CValue const *f_FindEqual(tf_CKey &&_Key) const noexcept;
		template <typename tf_CKey>
		DMibReturnsPart() constexpr t_CValue *f_FindEqual(tf_CKey &&_Key) noexcept;

		template <typename tf_CKey>
		DMibReturnsPart() constexpr t_CValue *f_FindSmallestGreaterThanEqual(tf_CKey &&_Key) noexcept;
		template <typename tf_CKey>
		DMibReturnsPart() constexpr t_CValue const *f_FindSmallestGreaterThanEqual(tf_CKey &&_Key) const noexcept;

		template <typename tf_CKey>
		DMibReturnsPart() constexpr t_CValue *f_FindLargestLessThanEqual(tf_CKey &&_Key) noexcept;
		template <typename tf_CKey>
		DMibReturnsPart() constexpr t_CValue const *f_FindLargestLessThanEqual(tf_CKey &&_Key) const noexcept;

		DMibReturnsPart() constexpr t_CValue *f_FindSmallest() noexcept;
		DMibReturnsPart() constexpr t_CValue const *f_FindSmallest() const noexcept;

		DMibReturnsPart() constexpr t_CValue *f_FindLargest() noexcept;
		DMibReturnsPart() constexpr t_CValue const *f_FindLargest() const noexcept;

		DMibReturnsPart() constexpr t_CKey const *f_FindSmallestKey() const noexcept;
		DMibReturnsPart() constexpr t_CKey const *f_FindLargestKey() const noexcept;

		// Remove operations
		// Same exception-safety guarantee as f_Insert().
		template <typename tf_CKey>
		constexpr bool f_Remove(tf_CKey &&_Key);

		// Same exception-safety guarantee as f_Insert().
		constexpr void f_Remove(t_CValue *_pValue);
		// Same exception-safety guarantee as f_Insert().
		constexpr void f_Remove(t_CValue const *_pValue);

		// Iterator access
		constexpr CIterator f_GetIterator() noexcept;
		constexpr CIteratorConst f_GetIterator() const noexcept;
		constexpr CIteratorReverse f_GetIteratorReverse() noexcept;
		constexpr CIteratorReverseConst f_GetIteratorReverse() const noexcept;

		template <typename tf_CKey>
		constexpr CIterator f_GetIterator(tf_CKey &&_Key) noexcept;
		template <typename tf_CKey>
		constexpr CIteratorConst f_GetIterator(tf_CKey &&_Key) const noexcept;

		template <typename tf_CKey>
		constexpr CIterator f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key) noexcept;
		template <typename tf_CKey>
		constexpr CIteratorConst f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key) const noexcept;

		template <typename tf_CKey>
		constexpr CIterator f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key) noexcept;
		template <typename tf_CKey>
		constexpr CIteratorConst f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key) const noexcept;

		constexpr CKeys f_Keys() noexcept;
		constexpr CKeysConst f_Keys() const noexcept;
		constexpr CEntries f_Entries() noexcept;
		constexpr CEntriesConst f_Entries() const noexcept;

		// Stream support
		template <typename tf_CStream>
		constexpr void f_Feed(tf_CStream &_Stream) const;

		template <typename tf_CStream>
		constexpr void f_Consume(tf_CStream &_Stream);

		// Format support
		template <typename tf_COutput>
		constexpr void f_Format(tf_COutput &_Output, CFormatOptions const &_Options = {}) const;

		// Scan-optimized traversal (clusters across segment pairs)
		template <typename tf_FOnEntry>
		constexpr void f_Scan(DMibRunsGivenFunctionInPlace tf_FOnEntry &&_fOnEntry) const;

		// Debug validation (returns false on invariant violation)
		constexpr bool f_Debug_Validate(NStr::CStr *_pOutError = nullptr) const;

		// Stats access (only valid if mc_bStats is true)
		DMibReturnsPart() constexpr CStats const &f_GetStats() const noexcept
			requires (t_Options.m_bStats)
		;
		constexpr void f_ResetStats() noexcept
			requires (t_Options.m_bStats)
		;

		// Same exception-safety guarantee as f_Insert().
		template <typename tf_CKey, typename ...tfp_CParam>
		DMibReturnsPart() constexpr t_CValue &operator [] (tf_CKey &&_Key, tfp_CParam && ...p_Params);

		template <typename tf_CKey>
		DMibReturnsPart() constexpr t_CValue const &operator [] (tf_CKey &&_Key) const;

		// Same exception-safety guarantee as f_Insert().
		template <typename tf_CKey, typename ...tfp_CParam>
		DMibReturnsPart() constexpr TCPackedMapResult<t_CKey, t_CValue> operator () (tf_CKey &&_Key, tfp_CParam && ...p_Params);

		// Comparison operators
		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator, CPackedMapOptions tf_Options>
		constexpr auto operator == (TCPackedMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator, tf_Options> const &_Other) const
			noexcept(noexcept(fg_GetType<t_CKey const &>() == fg_GetType<tf_CKey const &>()) && noexcept(fg_GetType<t_CValue const &>() == fg_GetType<tf_CValue const &>()))
			-> bool
		;

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator, CPackedMapOptions tf_Options>
		constexpr auto operator <=> (TCPackedMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator, tf_Options> const &_Other) const
			noexcept(noexcept(fg_GetType<t_CKey const &>() <=> fg_GetType<tf_CKey const &>()) && noexcept(fg_GetType<t_CValue const &>() <=> fg_GetType<tf_CValue const &>()))
		;

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator, CPackedMapOptions tf_Options>
		constexpr auto f_CompareLexicographical(TCPackedMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator, tf_Options> const &_Other) const
			noexcept(noexcept(fg_GetType<t_CKey const &>() <=> fg_GetType<tf_CKey const &>()) && noexcept(fg_GetType<t_CValue const &>() <=> fg_GetType<tf_CValue const &>()))
		;

		static constexpr pfp64 mc_LeafLowerBound = t_Options.m_LeafLowerBound;   // Leaf lower bound (prevents underflow, ensures O(log² n) amortized)
		static constexpr pfp64 mc_RootLowerBound = t_Options.m_RootLowerBound;   // Root lower bound
		static constexpr pfp64 mc_LeafUpperBound = t_Options.m_LeafUpperBound;   // Leaf upper bound (full segment)
		static constexpr pfp64 mc_RootUpperBound = t_Options.m_RootUpperBound;   // Root upper bound
		static constexpr pfp64 mc_ResizeThreshold = t_Options.m_ResizeThreshold; // Shrink threshold

	protected:
		template <typename, typename, typename, typename, CPackedMapOptions>
		friend struct TCPackedMap;

		template <typename, bool, bool>
		friend struct TCPackedMapIterator;

		template <typename, bool, bool>
		friend struct TCPackedMapKeyIterator;

		template <typename, bool, bool>
		friend struct TCPackedMapKeyValueIterator;

		static_assert(t_Options.m_MinSegments > 0, "PackedMap mc_MinSegments must be greater than 0");
		static_assert(t_Options.m_DetectorQueueSize > 0, "PackedMap mc_DetectorQueueSize must be greater than 0");
		static_assert(t_Options.m_MaxCapacityBits < sizeof(umint) * 8, "PackedMap mc_MaxCapacityBits must be smaller than the number of bits in umint");

		// Marked interval in element positions (global positions within the window)
		// Per paper: either a 2-element interval (kbwd/kfwd hotspot) or whole segment range
		struct CMarkedInterval
		{
			umint m_iStartElem;  // Start element position (inclusive)
			umint m_iEndElem;    // End element position (exclusive)
			smint m_SignedScore; // +1 insert-heavy, -1 delete-heavy
		};

		// NOLINTNEXTLINE(malterlib-member-order): CReciprocalTable and CCalibratorLayout use it
		static constexpr uint16 mcp_MaxCalibratorLevels = t_Options.m_MaxCapacityBits; // Supports up to 2^mc_MaxCapacityBits segments

		// NOLINTNEXTLINE(malterlib-member-order): CSegmentMeta_Adaptive uses it
		static constexpr umint mcp_DetectorQueueSize = t_Options.m_DetectorQueueSize; // Number of timestamps per segment (ring buffer Q)

		// Use fixed-point density math when max capacity exceeds pfp64 precision (53-bit mantissa).
		// Max capacity ≈ 2^mc_MaxCapacityBits / mc_RootUpperBound; safe for float when < 2^52.
		static constexpr bool mcp_bUseFixedPoint = [] -> bool // NOLINT(malterlib-member-order): CLevelDensityBounds uses it
			{
				if (t_Options.m_MaxCapacityBits >= 63)
					return true;
				return (pfp64)(uint64(1) << t_Options.m_MaxCapacityBits) >= mc_RootUpperBound * (pfp64)(uint64(1) << 52);
			}
			()
		;

		// NOLINTNEXTLINE(malterlib-member-order): mcp_MaxLevels uses it
		static constexpr uint16 mcp_Fanout = 8; // Branching factor (cache line friendly)
		// NOLINTNEXTLINE(malterlib-member-order): mcp_MaxLevels uses it
		static constexpr uint16 mcp_FanoutBits = gc_HighestBitSet<mcp_Fanout>; // log2(fanout)
		// NOLINTNEXTLINE(malterlib-member-order): CIndexLayout uses it
		static constexpr uint16 mcp_MaxLevels = (t_Options.m_MaxCapacityBits + mcp_FanoutBits - 1) / mcp_FanoutBits; // Maximum index depth (supports up to fanout^MaxLevels segments)

		// NOLINTNEXTLINE(malterlib-member-order): CIndexEntry and CIndexValidStorage use it
		static constexpr bool mcp_bIndexStoresKeys = NTraits::cIsNothrowCopyConstructible<t_CKey> && NTraits::cIsNothrowCopyAssignable<t_CKey>;

		// Segment metadata - per-segment count and detector state
		static constexpr bool mcp_bDetectorStoresKeys // NOLINT(malterlib-member-order): CDetectorKeysStorage uses it
			= t_Options.m_bAdaptive && t_Options.m_bDetectorStoresKeys && NTraits::cIsNothrowCopyConstructible<t_CKey> && NTraits::cIsNothrowCopyAssignable<t_CKey>
		;

		// Static allocator sizing for rebalance temporaries (covers up to ~64 segments without heap)
		static constexpr umint mcp_nMarkedIntervalStaticSize = 64 * sizeof(CMarkedInterval); // NOLINT(malterlib-member-order): CMarkedIntervalAllocator uses it

		struct CReciprocalTable
		{
			constexpr CReciprocalTable() noexcept;

			umint m_Values[mcp_MaxCalibratorLevels] = {};
		};

		// Scratch buffers may reuse the map allocator only when it is stateless and default-constructible.
		// Stateful allocators can require constructor arguments or impose allocation constraints.
		using CScratchAllocator = TCConditional<NTraits::cIsEmpty<t_CAllocator> && NTraits::cIsConstructibleWith<t_CAllocator>, t_CAllocator, NMemory::CAllocator_Heap>;

		using CMarkedIntervalAllocator = NMemory::TCAllocator_Static<mcp_nMarkedIntervalStaticSize, 16, CScratchAllocator>;
		using CMarkedIntervalVector = TCVector<CMarkedInterval, CMarkedIntervalAllocator>;

		// Precomputed density bounds for a given calibrator level, independent of capacity.
		struct CLevelDensityBounds
		{
			using CThreshold = TCConditional<!mcp_bUseFixedPoint, pfp64, umint>;

			CThreshold m_LowerBound;
			CThreshold m_UpperBound;
		};

		struct CDetectorKeys
		{
			NStorage::TCOptional<t_CKey> m_BackwardRunLengthValue; // Stored successor key (kbwd.value)
			NStorage::TCOptional<t_CKey> m_ForwardRunLengthValue;  // Stored predecessor key (kfwd.value)
		};

		struct CDetectorKeys_StoreSlot
		{
			NStorage::TCOptional<umint> m_BackwardRunLengthSlot;
			NStorage::TCOptional<umint> m_ForwardRunLengthSlot;
		};

		using CDetectorKeysStorage = TCConditional<mcp_bDetectorStoresKeys, CDetectorKeys, CDetectorKeys_StoreSlot>;

		struct CSegmentMeta_Adaptive
		{
			CDetectorKeysStorage m_DetectorKeys;
			uint32 m_Timestamps[mcp_DetectorQueueSize] = {};
			uint16 m_Count = 0;
			uint16 m_BackwardRunLength = 0;
			uint16 m_ForwardRunLength = 0;
			int16 m_NetBalance = 0;
			int8 m_LastOpSign = 0; // +1 insert, -1 delete, 0 unknown
			uint8 m_iQueueHead = 0;
			uint8 m_QueueCount = 0;
		};

		struct CSegmentMeta_NonAdaptive
		{
			uint16 m_Count = 0;
		};

		using CSegmentMeta = TCConditional<t_Options.m_bAdaptive, CSegmentMeta_Adaptive, CSegmentMeta_NonAdaptive>;

		struct CStats_Empty
		{
		};

		using CStatsStorage = TCConditional<t_Options.m_bStats, CStats, CStats_Empty>;

		using CIndexEntry = TCConditional<mcp_bIndexStoresKeys, t_CKey, umint>;
		using CIndexValidStorage = TCConditional<mcp_bIndexStoresKeys, uint8 *, CEmpty>;
		using CCalibratorCount = umint;

		using CTimeCounterStorage = TCConditional<t_Options.m_bAdaptive, uint32, CEmpty>;

		// Main data header - all arrays in one allocation
		struct CPackedMapData
		{
			constexpr inline_small void f_SetIndexEntryValid(umint _iEntry, bool _bValid) noexcept;
			constexpr inline_small bool f_GetIndexEntryValid(umint _iEntry) const noexcept;
			constexpr inline_small void f_DestroyIndexEntries() noexcept;
			constexpr inline_small void f_SetIndexEntry(umint _iEntry, CIndexEntry const &_Entry) noexcept;
			constexpr inline_small void f_ClearIndexEntry(umint _iEntry) noexcept;

			// Cached pointers (set on allocation)
			DMibOwnedPart t_CKey *m_pKeys = nullptr;
			DMibOwnedPart t_CValue *m_pValues = nullptr;
			CIndexEntry *m_pIndex = nullptr;                              // All index entries (all levels packed)
			umint *m_pLevelOffsets = nullptr;                             // Offset into m_pIndex for each level
			DMibNoUniqueAddress CIndexValidStorage m_IndexValidStorage{}; // Validity bitmask for key-stored entries (1 bit per entry)
			CCalibratorCount *m_pCalibratorCounts = nullptr;              // Calibrator tree counts (all levels packed)
			umint *m_pCalibratorOffsets = nullptr;                        // Offset into m_pCalibratorCounts for each level
			DMibOwnedPart CSegmentMeta *m_pSegmentMeta = nullptr;

			umint m_nElements = 0;                                      // Total element count
			umint m_nSegments = 0;                                      // Number of segments
			umint m_AllocSize = 0;                                      // Size of allocation
			umint m_Capacity = 0;                                       // Total capacity (m_nSegments * SegmentSize)
			umint m_nStaticIndexTotalEntries = 0;                       // Total entries across all levels
			umint m_nCalibratorTreeTotalEntries = 0;                    // Total entries across all levels (~2*nSegments)
			DMibNoUniqueAddress CTimeCounterStorage m_TimeCounter = {}; // Global monotonic counter for detector timestamps
			uint16 m_nStaticIndexLevels = 0;                            // Number of levels (1 = leaf only)
			uint16 m_nCalibratorTreeLevels = 0;                         // Number of levels (ceil(log2(nSegments)) + 1)
		};

		// Static index helpers (multi-level B+-tree-like index)
		struct CIndexLayout
		{
			umint m_LevelSizes[mcp_MaxLevels];   // Size of each level
			umint m_LevelOffsets[mcp_MaxLevels]; // Offset for each level in packed array
			umint m_nTotalEntries;               // Total entries across all levels
			uint16 m_nLevels;                    // Number of levels
		};

		// Binary search within segment
		struct CSearchResult
		{
			umint m_iLocalPos; // Position within segment (relative to first element)
			bool m_bExists;    // Whether key was found
		};

		// Find global position (segment + local position)
		struct CFindResult
		{
			umint m_iSegment;
			umint m_iLocalPos; // Position relative to first element in segment
			umint m_iSlot;     // Absolute slot index in keys/values array
			bool m_bExists;
		};

		// Calibrator tree layout (binary tree of element counts for O(log n) density queries)
		struct CCalibratorLayout
		{
			umint m_LevelSizes[mcp_MaxCalibratorLevels];   // Size of each level
			umint m_LevelOffsets[mcp_MaxCalibratorLevels]; // Offset for each level in packed array
			umint m_nTotalEntries;                         // Total entries across all levels
			uint16 m_nLevels;                              // Number of levels
		};

		template <typename ...tfp_CAllocatorParams, typename ...tfp_CCompareParams, umint ...tfp_IndicesAllocator, umint ...tfp_IndicesCompare>
		constexpr TCPackedMap
			(
				NMeta::TCIndices<tfp_IndicesAllocator...> const &_IndexSequenceAllocator
				, NMeta::TCIndices<tfp_IndicesCompare...> const &_IndexSequuenceCompare
				, CAllocatorConstructTag &&_AllocatorTag
				, CCompareConstructTag &&_CompareTag
				, TCConstruct<void, tfp_CAllocatorParams...> &&_ConstructAllocator
				, TCConstruct<void, tfp_CCompareParams...> &&_ConstructCompare
			)
		;

		template <typename tf_CProbeKey>
		static constexpr void fsp_StaticAssertNothrowCompareProbeToStoredKey() noexcept;

		template <typename tf_CProbeKey>
		static constexpr void fsp_StaticAssertNothrowCompareStoredKeyToProbe() noexcept;

		// floor(density * capacity) — dispatches to fixed-point or float based on mcp_bUseFixedPoint
		static constexpr umint fsp_ScaledMulFloor(umint _ScaledDensity, umint _Capacity) noexcept;

		// ceil(density * capacity) — dispatches to fixed-point or float based on mcp_bUseFixedPoint
		static constexpr umint fsp_ScaledMulCeil(umint _ScaledDensity, umint _Capacity) noexcept;

		// ceil(nElements / density) — dispatches to fixed-point or float based on mcp_bUseFixedPoint
		static constexpr umint fsp_ScaledDivCeil(umint _nElements, umint _ScaledDensity) noexcept;

		// Exact unsigned integer division via reciprocal multiply for small dividends.
		// Precondition: _Dividend <= DensityScale * (MaxCalibratorLevels - 1), _Divisor in [1, MaxCalibratorLevels)
		static constexpr umint fsp_ReciprocalDivide(umint _Dividend, umint _Divisor) noexcept;

		// Remove helper (shared by key and pointer remove overloads)
		constexpr void fp_RemoveAtPosition(CPackedMapData *_pData, umint _iSegment, umint _iLocalPos);
		constexpr void fp_Clear(bool _bKeepBacking, t_CAllocator &_Allocator);

		// Segment helpers
		static constexpr umint fsp_GetSegmentStart(umint _iSegment) noexcept;
		static constexpr umint fsp_GetSegmentEnd(umint _iSegment) noexcept;
		static constexpr bool fsp_IsOddSegment(umint _iSegment) noexcept;
		static constexpr umint fsp_GetSegmentFirstSlot(umint _iSegment, umint _Count) noexcept;

		// Allocation helpers
		constexpr umint fp_CalculateAllocSize(umint _nSegments, umint &o_Alignment) const noexcept;
		constexpr void fp_AllocInitial(umint _nSegments = 0);
		constexpr void fp_ReserveForElementCount(umint _nElements);
		constexpr void fp_Resize(umint _nNewSegments);
		constexpr void fp_SetupCachedPointers(CPackedMapData *_pData) noexcept;

		static constexpr CIndexLayout fsp_ComputeIndexLayout(umint _nSegments) noexcept;
		static constexpr umint fsp_StaticIndexSizeBytes(umint _nSegments) noexcept;
		template <typename tf_CKey>
		static constexpr umint fsp_FindSegmentForKey(CPackedMapData const *_pData, t_CCompare const &_Compare, tf_CKey const &_Key) noexcept;
		static constexpr umint fsp_FindPrevNonEmptySegment(CPackedMapData const *_pData, umint _iSegment) noexcept;
		static constexpr umint fsp_FindNextNonEmptySegment(CPackedMapData const *_pData, umint _iSegment) noexcept;
		static constexpr umint fsp_FindLeftmostValidLeaf(CPackedMapData const *_pData, umint _iLevel, umint _iEntry) noexcept;
		static constexpr umint fsp_FindRightmostValidLeaf(CPackedMapData const *_pData, umint _iLevel, umint _iEntry) noexcept;
		constexpr void fp_RebuildStaticIndex(CPackedMapData *_pData) noexcept;
		constexpr void fp_RebuildStaticIndexRange(CPackedMapData *_pData, umint _iStartSeg, umint _iEndSeg) noexcept;
		constexpr void fp_UpdateStaticIndexEntry(CPackedMapData *_pData, umint _iSegment) noexcept;
		constexpr void fp_BuildIndexLevel(CPackedMapData *_pData, umint _iLevel) noexcept;
		constexpr bool fp_CompareIndexEntry(CPackedMapData const *_pData, umint _iEntry, t_CKey const &_Key) const noexcept; // Returns true if entry < key

		// Validity bitmask helpers (for key-stored entries)
		static constexpr umint fsp_IndexValidityArraySizeBytes(umint _nTotalEntries) noexcept;

		template <typename tf_CKey>
		static constexpr CSearchResult fsp_BinarySearchInSegment(CPackedMapData const *_pData, t_CCompare const &_Compare, umint _iSegment, tf_CKey const &_Key) noexcept;

		template <typename tf_CKey>
		static constexpr CFindResult fsp_Find(CPackedMapData const *_pData, t_CCompare const &_Compare, tf_CKey const &_Key) noexcept;

		template <typename tf_CKey>
		static constexpr umint fsp_FindEqualSlot(CPackedMapData const *_pData, t_CCompare const &_Compare, tf_CKey const &_Key) noexcept;
		template <typename tf_CKey>
		static constexpr umint fsp_FindSmallestGreaterThanEqualSlot(CPackedMapData const *_pData, t_CCompare const &_Compare, tf_CKey const &_Key) noexcept;
		template <typename tf_CKey>
		static constexpr umint fsp_FindLargestLessThanEqualSlot(CPackedMapData const *_pData, t_CCompare const &_Compare, tf_CKey const &_Key) noexcept;
		static constexpr umint fsp_FindSmallestSlot(CPackedMapData const *_pData) noexcept;
		static constexpr umint fsp_FindLargestSlot(CPackedMapData const *_pData) noexcept;

		static constexpr umint fsp_ComputeRank(CPackedMapData const *_pData, umint _iSegment, umint _iLocalPos) noexcept;
		static constexpr umint fsp_FindSlotByRank(CPackedMapData const *_pData, umint _Rank) noexcept;

		// Shift operations
		constexpr umint fp_ShiftRightInSegment(CPackedMapData *_pData, umint _iSegment, umint _iLocalPos);
		constexpr void fp_ShiftLeftInSegment(CPackedMapData *_pData, umint _iSegment, umint _iLocalPos);

		// Calibrator tree helpers (density thresholds by level)
		constexpr umint fp_CalibratorLevelCount(umint _nSegments) const noexcept;
		constexpr void fp_GetLevelThresholds(umint _iLevel, umint _nLevels, umint &o_ScaledLowerBound, umint &o_ScaledUpperBound) const noexcept;
		constexpr umint fp_GetLevelLowerThreshold(umint _iLevel, umint _nLevels) const noexcept;
		constexpr umint fp_GetLevelUpperThreshold(umint _iLevel, umint _nLevels) const noexcept;

		// Compute density bounds for a given level (independent of capacity).
		constexpr CLevelDensityBounds fp_GetLevelDensityBounds(umint _iLevel, umint _nLevels) const noexcept;

		// Apply precomputed density bounds to a specific capacity.
		constexpr void fp_ElementBoundsFromDensity(CLevelDensityBounds const &_DensityBounds, umint _Capacity, umint &o_nMinElements, umint &o_nMaxElements) const noexcept;

		// Compute element bounds directly for a given level and capacity.
		// When mcp_bUseFixedPoint=false, uses the original direct pfp64 computation (no scaled integer round-trip).
		constexpr void fp_GetLevelElementBounds(umint _iLevel, umint _nLevels, umint _Capacity, umint &o_nMinElements, umint &o_nMaxElements) const noexcept;

		constexpr CCalibratorLayout fp_ComputeCalibratorLayout(umint _nSegments) const noexcept;
		constexpr umint fp_CalibratorTreeSizeBytes(umint _nSegments) const noexcept;
		constexpr void fp_InitializeCalibratorCounts(CPackedMapData *_pData) noexcept;
		constexpr void fp_UpdateCalibratorCountsRange(CPackedMapData *_pData, umint _iStartSeg, umint _iEndSeg) noexcept;
		constexpr void fp_UpdateCalibratorCountOnDelta(CPackedMapData *_pData, umint _iSegment, int32 _nDelta) noexcept;
		constexpr umint fp_GetCalibratorWindowCount(CPackedMapData const *_pData, umint _iLevel, umint _iWindowIndex) const noexcept;

		// Rebalancing
		constexpr bool fp_SegmentNeedsRebalance(CPackedMapData const *_pData, umint _iSegment) const noexcept;
		constexpr bool fp_SegmentNeedsRebalanceAfterDelete(CPackedMapData const *_pData, umint _iSegment) const noexcept;
		constexpr void fp_RebalanceFromSegment(CPackedMapData *_pData, umint _iSegment);
		constexpr NStorage::TCTuple<umint, umint, umint> fp_FindRebalanceWindow(CPackedMapData const *_pData, umint _iSegment) const noexcept;
		constexpr void fp_EvenRedistribute(CPackedMapData *_pData, umint _iStartSeg, umint _iEndSeg, umint _iWindowLevel, umint _nGlobalLevels);
		constexpr auto fp_ValidateRedistributeDensityBounds
			(
				CPackedMapData const *_pData
				, umint _iStartSeg
				, umint _iEndSeg
				, umint _nTotalElements
				, umint _nGlobalLevels
				, ch8 const *_pLabel
			)
			const noexcept
			-> bool
		;

		// Adaptive rebalancing (optional, implements RMA paper's Detector + Calibrator tree)
		constexpr void fp_RecordInsertion(CPackedMapData *_pData, umint _iSegment, t_CKey const *_pPrevKey, t_CKey const *_pNextKey) noexcept;
		constexpr void fp_RecordDeletion(CPackedMapData *_pData, umint _iSegment, t_CKey const *_pPrevKey, t_CKey const *_pNextKey) noexcept;
		constexpr void fp_ResetDetectorState(CPackedMapData *_pData, umint _iSegment);
		constexpr void fp_CopyDetectorStateScaled(CSegmentMeta &_Out, CSegmentMeta const &_In, umint _Overlap, umint _SourceCount);
		constexpr bool fp_IsSegmentMarked(CPackedMapData const *_pData, umint _iSegment) const noexcept;

		constexpr void fp_FindMarkedIntervals(CPackedMapData const *_pData, umint _iStartSeg, umint _iEndSeg, CMarkedIntervalVector &_OutIntervals);
		constexpr void fp_AdaptiveRedistribute(CPackedMapData *_pData, umint _iStartSeg, umint _iEndSeg, umint _iWindowLevel, umint _nGlobalLevels);

		constexpr bool fp_GetPrevNextKeys(CPackedMapData const *_pData, umint _iSegment, umint _iLocalPos, t_CKey const * &_pPrevKey, t_CKey const * &_pNextKey) const noexcept;
		constexpr void fp_AdjustDetectorSlotsOnShift(CPackedMapData *_pData, umint _iSegment, umint _iStartSlot, umint _iEndSlot, umint _Delta) noexcept;
		constexpr void fp_ClearDetectorSlotAt(CPackedMapData *_pData, umint _iSegment, umint _iSlot) noexcept;

		// Stats helpers
		constexpr void fp_StatsAddMoves(umint _nMoves) noexcept;
		constexpr void fp_StatsAddShiftMoves(umint _nMoves) noexcept;
		constexpr void fp_StatsAddRebalanceMoves(umint _nMoves) noexcept;
		constexpr void fp_StatsAddResizeMoves(umint _nMoves) noexcept;
		constexpr void fp_StatsAddRebalanceWindow(umint _nElements, umint _nSegments) noexcept;
		constexpr void fp_StatsAddRebalance() noexcept;
		constexpr void fp_StatsAddResize() noexcept;
		constexpr void fp_StatsAddEvenRedistribute() noexcept;
		constexpr void fp_StatsAddAdaptiveRedistribute() noexcept;
		constexpr void fp_StatsAddMarkedIntervals(umint _nIntervals, umint _nIntervalElements, umint _nSegments) noexcept;
		constexpr void fp_StatsAddAdaptiveIntervalKinds
			(
				umint _nTwoElementIntervals
				, umint _nWholeSegmentIntervals
				, umint _nBackwardRunLengthTriggered
				, umint _nForwardRunLengthTriggered
				, umint _nTwoElementIntervalFailures
			)
			noexcept
		;
		constexpr void fp_StatsAddAdaptiveSplitNoIntervals() noexcept;
		constexpr void fp_StatsAddAdaptiveSplitTooBig() noexcept;
		constexpr void fp_StatsAddAdaptiveWindow
			(
				umint _nTimestamps
				, umint _nSegmentsWithTimestamps
				, umint _nSegmentsAnyAbovePercentile
				, umint _nSegmentsHalfAbovePercentile
				, umint _nSegmentsThreeQuarterAbovePercentile
				, umint _nHotSegments
				, bool _bPercentileIsMax
			)
			noexcept
		;
		constexpr void fp_StatsAddDetectorRemap(umint _nSegments, umint _nOverlapChecks, umint _nTransfers) noexcept;
		constexpr void fp_StatsAddRebalanceDecision(bool _bInsertTrigger, umint _iFirstViolationLevel, umint _iChosenLevel) noexcept;
		constexpr void fp_StatsAddRebalanceAlloc(bool _bHeap) noexcept;

		// Density-bounded recursive distribution of elements across segments
		constexpr void fp_DistributeElements(umint *_pTargets, umint _iStart, umint _iEnd, umint _nElements, umint _iLocalLevel, umint _iWindowLevel, umint _nGlobalLevels) const noexcept;

		static constexpr uint16 mcp_RunLengthCap = 1000;           // Saturation cap for backward/forward run-length counters
		static constexpr uint16 mcp_NetBalanceCap = 1000;          // Saturation cap for sc counter
		static constexpr uint16 mcp_RunLengthHotnessThreshold = 8; // θSC threshold for run-length counters

		// Fixed-point density representation: density = ScaledValue / mcp_DensityScale
		// All runtime density math uses integer arithmetic with this scale factor.
		static constexpr umint mcp_DensityScaleBits = fg_Min(umint(20), umint(sizeof(void *) * 8) / 2 - 1);
		static constexpr umint mcp_DensityScale = umint(1) << mcp_DensityScaleBits;
		// Truncate (floor) scaled constants so they are always <= the exact float value.
		// This ensures fsp_ScaledMulCeil for lower bounds and fsp_ScaledMulFloor for upper
		// bounds produce element counts identical to the original floating-point code.
		static constexpr umint mcp_LeafLowerBoundScaled = (umint)(mc_LeafLowerBound * mcp_DensityScale);
		static constexpr umint mcp_RootLowerBoundScaled = (umint)(mc_RootLowerBound * mcp_DensityScale);
		static constexpr umint mcp_LeafUpperBoundScaled = (umint)(mc_LeafUpperBound * mcp_DensityScale);
		static constexpr umint mcp_RootUpperBoundScaled = (umint)(mc_RootUpperBound * mcp_DensityScale);
		static constexpr umint mcp_ResizeThresholdScaled = (umint)(mc_ResizeThreshold * mcp_DensityScale);

		static constexpr bool mcp_bUseReciprocalDivide = false; // sizeof(void *) >= 8; // Not safe for 32 bit

		// Density bound monotonicity: lower bounds increase toward root, upper bounds decrease.
		// This guarantees the interpolation deltas have known signs, enabling branchless unsigned arithmetic.
		static_assert(mc_LeafLowerBound >= 0.0, "Leaf lower bound must be >= 0.0");
		static_assert(mc_RootLowerBound >= 0.0, "Root lower bound must be >= 0.0");
		static_assert(mc_LeafUpperBound >= 0.0, "Leaf upper bound must be >= 0.0");
		static_assert(mc_RootUpperBound > 0.0, "Root upper bound must be > 0.0");
		static_assert(mc_RootUpperBound <= 1.0, "Root upper bound must be <= 1.0");
		static_assert(mc_ResizeThreshold >= 0.0, "Resize threshold must be >= 0.0");
		static_assert(mc_ResizeThreshold <= 1.0, "Resize threshold must be <= 1.0");
		static_assert(mc_RootLowerBound >= mc_LeafLowerBound, "Lower bound must increase from leaf to root");
		static_assert(mc_LeafUpperBound >= mc_RootUpperBound, "Upper bound must decrease from leaf to root");
		static_assert(mc_LeafUpperBound >= mc_LeafLowerBound, "Upper bound must be >= lower bound at leaf");
		static_assert(mc_RootUpperBound >= mc_RootLowerBound, "Upper bound must be >= lower bound at root");
		static_assert(mc_LeafUpperBound <= 1.0, "Leaf upper bound must be <= 1.0");
		static_assert(mcp_RootUpperBoundScaled > 0, "Root upper bound must remain positive after fixed-point scaling");

		// Precomputed unsigned deltas for interpolation (signs are known at compile time)
		static constexpr umint mcp_LowerBoundDeltaScaled = mcp_RootLowerBoundScaled - mcp_LeafLowerBoundScaled; // >= 0
		static constexpr umint mcp_UpperBoundDeltaScaled = mcp_LeafUpperBoundScaled - mcp_RootUpperBoundScaled; // >= 0

		// Reciprocal table for divide-free threshold interpolation.
		// Replaces division by Divisor in [1, mcp_MaxCalibratorLevels) with
		// multiply+shift: floor(|x| / d) == (|x| * R[d]) >> S.
		// The shift is sized so that the intermediate |x| * R[d] fits in signed umint.
		// Max dividend: mcp_DensityScale * (mcp_MaxCalibratorLevels - 1).
		// Exact when max dividend <= 2^mcp_ReciprocalShift.
		static constexpr umint mcp_ReciprocalShift = (umint)sizeof(umint) * 8 - 2 - mcp_DensityScaleBits - gc_HighestBitSet<mcp_MaxCalibratorLevels>;

		static constexpr CReciprocalTable mcp_ReciprocalTable = {};

		// Exception safety: noexcept traits for specialization
		static constexpr bool mcp_bNothrowElementMove = NTraits::cIsNothrowMoveConstructible<t_CKey> && NTraits::cIsNothrowMoveConstructible<t_CValue>;
		static constexpr bool mcp_bNothrowElementCopy = NTraits::cIsNothrowCopyConstructible<t_CKey> && NTraits::cIsNothrowCopyConstructible<t_CValue>;

		static constexpr umint mcp_SegmentSize = [] -> umint
			{
				if constexpr (t_Options.m_SegmentBytes > 0)
				{
					constexpr umint c_ElementBytes = (umint)sizeof(t_CKey) + (umint)sizeof(t_CValue);
					constexpr umint c_ByBytes = (c_ElementBytes > 0) ? (t_Options.m_SegmentBytes / c_ElementBytes) : (umint)0;
					return (c_ByBytes > 0) ? c_ByBytes : (umint)1;
				}
				else
					return t_Options.m_SegmentSize;
			}
			()
		;
		static_assert(mcp_SegmentSize > 0, "PackedMap segment size must be greater than 0");
		static_assert(mcp_SegmentSize <= TCLimitsInt<uint16>::mc_Max, "PackedMap segment size exceeds the 16-bit per-segment count storage");

		// Internal data
		DMibNoUniqueAddress CStatsStorage mp_Stats;
		DMibNoUniqueAddress t_CAllocator mp_Allocator;
		DMibNoUniqueAddress t_CCompare mp_Compare;
		DMibOwnedPart CPackedMapData *mp_pData = nullptr;
	};

	// Type alias for default options (same as TCPackedMap with default template arguments)
	template <typename t_CKey, typename t_CValue, typename t_CCompare = NMib::CSort_Default, typename t_CAllocator = NMib::NMemory::CAllocator_Heap>
	using TCPackedMapDefault = TCPackedMap<t_CKey, t_CValue, t_CCompare, t_CAllocator>;
}

// Include implementations
#include "PackedMap/Malterlib_Container_PackedMap.hpp"
