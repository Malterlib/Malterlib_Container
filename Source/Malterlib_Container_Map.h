// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

#include <Mib/Intrusive/AVLTree>

#include "Map/Malterlib_Container_Map_Helpers.hpp"

#include "Map/Malterlib_Container_Map_Node.h"
#include "Map/Malterlib_Container_Map_Result.h"
#include "Map/Malterlib_Container_Map_Iterator.h"

#include "Map/Malterlib_Container_Map_Helpers_Compare.hpp"

namespace NMib::NContainer
{
	enum class EMapOperationPolicy
	{
		mc_PreferLeft    // On key collision, keep left value
		, mc_PreferRight // On key collision, keep right value
		, mc_Fastest     // Use whichever side allows best move optimization
	};

	template <typename t_CKey, typename t_CValue, typename t_CCompare = NMib::CSort_Default, typename t_CAllocator = NMib::NMemory::CAllocator_Heap>
	struct TCMap;

	template <typename t_CKey, typename t_CValue, typename t_CCompare, typename t_CAllocator>
	struct DMibEntryContainer(t_CValue) TCMap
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
		using CValueNoRef = NTraits::TCRemoveReference<t_CValue>;
		using CNode = TCMapNode<t_CKey, t_CValue>;
		using CNodeDestructive = TCDestructiveMapNode<t_CKey, t_CValue>;
		using CNodeHandle = TCMapNodeHandle<CNodeDestructive, t_CAllocator>;

		using CMapper = NPrivate::TCMapMapper<CNodeDestructive>;
		using CConditionalMapper = NPrivate::TCMapConditionalMapper<TCMap>;

		using CIterator = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_None>;
		using CIteratorConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_Const>;
		using CIteratorReverse = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_Reverse>;
		using CIteratorReverseConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_ReverseConst>;
		using CIteratorBidirectional = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_Bidirectional>;
		using CIteratorBidirectionalConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_BidirectionalConst>;
		using CIteratorBidirectionalReverse = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_BidirectionalReverse>;
		using CIteratorBidirectionalReverseConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_BidirectionalReverseConst>;

		using CKeyIterator = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_None>;
		using CKeyIteratorConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_Const>;
		using CKeyIteratorReverse = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_Reverse>;
		using CKeyIteratorReverseConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_ReverseConst>;
		using CKeyIteratorBidirectional = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_Bidirectional>;
		using CKeyIteratorBidirectionalConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_BidirectionalConst>;
		using CKeyIteratorBidirectionalReverse = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_BidirectionalReverse>;
		using CKeyIteratorBidirectionalReverseConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_BidirectionalReverseConst>;

		using CKeyValueIterator = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_None>;
		using CKeyValueIteratorConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_Const>;
		using CKeyValueIteratorReverse = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_Reverse>;
		using CKeyValueIteratorReverseConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_ReverseConst>;
		using CKeyValueIteratorBidirectional = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_Bidirectional>;
		using CKeyValueIteratorBidirectionalConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_BidirectionalConst>;
		using CKeyValueIteratorBidirectionalReverse = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_BidirectionalReverse>;
		using CKeyValueIteratorBidirectionalReverseConst = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_BidirectionalReverseConst>;

		using CIteratorDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_Destructive>;
		using CIteratorReverseDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_ReverseDestructive>;
		using CIteratorBidirectionalDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_BidirectionalDestructive>;
		using CIteratorBidirectionalReverseDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Value, EMapIteratorFlags_BidirectionalReverseDestructive>;

		using CKeyIteratorDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_Destructive>;
		using CKeyIteratorReverseDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_ReverseDestructive>;
		using CKeyIteratorBidirectionalDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_BidirectionalDestructive>;
		using CKeyIteratorBidirectionalReverseDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_Key, EMapIteratorFlags_BidirectionalReverseDestructive>;

		using CKeyValueIteratorDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_Destructive>;
		using CKeyValueIteratorReverseDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_ReverseDestructive>;
		using CKeyValueIteratorBidirectionalDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_BidirectionalDestructive>;
		using CKeyValueIteratorBidirectionalReverseDestructive = NPrivate::TCMapIterator<TCMap, EMapIteratorAccess_KeyValue, EMapIteratorFlags_BidirectionalReverseDestructive>;

		struct CKeys
		{
			CKeys(DMibKeepsArgument TCMap &_Map);

			DMibGivesEntry CKeyIterator f_GetIterator();
			DMibGivesEntry CKeyIteratorReverse f_GetIteratorReverse();
			DMibGivesEntry CKeyIteratorBidirectional f_GetIteratorBidirectional();
			DMibGivesEntry CKeyIteratorBidirectionalReverse f_GetIteratorBidirectionalReverse();

			template <typename tf_CKey>
			DMibGivesEntry CKeyIterator f_GetIterator(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyIterator f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyIterator f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key);

			template <typename tf_CKey>
			DMibGivesEntry CKeyIteratorBidirectional f_GetIteratorBidirectional(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyIteratorBidirectional f_GetIteratorBidirectional_SmallestGreaterThanEqual(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyIteratorBidirectional f_GetIteratorBidirectional_LargestLessThanEqual(tf_CKey &&_Key);

		protected:
			TCMap &mp_Map;
		};

		struct CKeysConst
		{
			CKeysConst(DMibKeepsArgument TCMap const &_Map);

			CKeyIteratorConst f_GetIterator() const;
			CKeyIteratorReverseConst f_GetIteratorReverse() const;
			CKeyIteratorBidirectionalConst f_GetIteratorBidirectional() const;
			CKeyIteratorBidirectionalReverseConst f_GetIteratorBidirectionalReverse() const;

			template <typename tf_CKey>
			CKeyIteratorConst f_GetIterator(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyIteratorConst f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyIteratorConst f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key) const;

			template <typename tf_CKey>
			CKeyIteratorBidirectionalConst f_GetIteratorBidirectional(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyIteratorBidirectionalConst f_GetIteratorBidirectional_SmallestGreaterThanEqual(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyIteratorBidirectionalConst f_GetIteratorBidirectional_LargestLessThanEqual(tf_CKey &&_Key) const;

		private:
			TCMap const &mp_Map;
		};

		struct CEntries
		{
			CEntries(DMibKeepsArgument TCMap &_Map);

			DMibGivesEntry CKeyValueIterator f_GetIterator();
			DMibGivesEntry CKeyValueIteratorReverse f_GetIteratorReverse();
			DMibGivesEntry CKeyValueIteratorBidirectional f_GetIteratorBidirectional();
			DMibGivesEntry CKeyValueIteratorBidirectionalReverse f_GetIteratorBidirectionalReverse();

			template <typename tf_CKey>
			DMibGivesEntry CKeyValueIterator f_GetIterator(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyValueIterator f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyValueIterator f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key);

			template <typename tf_CKey>
			DMibGivesEntry CKeyValueIteratorBidirectional f_GetIteratorBidirectional(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyValueIteratorBidirectional f_GetIteratorBidirectional_SmallestGreaterThanEqual(tf_CKey &&_Key);
			template <typename tf_CKey>
			DMibGivesEntry CKeyValueIteratorBidirectional f_GetIteratorBidirectional_LargestLessThanEqual(tf_CKey &&_Key);

		protected:
			TCMap &mp_Map;
		};

		struct CEntriesConst
		{
			CEntriesConst(DMibKeepsArgument TCMap const &_Map);

			CKeyValueIteratorConst f_GetIterator() const;
			CKeyValueIteratorReverseConst f_GetIteratorReverse() const;
			CKeyValueIteratorBidirectionalConst f_GetIteratorBidirectional() const;
			CKeyValueIteratorBidirectionalReverseConst f_GetIteratorBidirectionalReverse() const;

			template <typename tf_CKey>
			CKeyValueIteratorConst f_GetIterator(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyValueIteratorConst f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyValueIteratorConst f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key) const;

			template <typename tf_CKey>
			CKeyValueIteratorBidirectionalConst f_GetIteratorBidirectional(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyValueIteratorBidirectionalConst f_GetIteratorBidirectional_SmallestGreaterThanEqual(tf_CKey &&_Key) const;
			template <typename tf_CKey>
			CKeyValueIteratorBidirectionalConst f_GetIteratorBidirectional_LargestLessThanEqual(tf_CKey &&_Key) const;

		private:
			TCMap const &mp_Map;
		};

		struct CKeysDestructive : public CKeys
		{
			CKeysDestructive(TCMap &&_Map);

			DMibRemovesEntries CKeyIteratorDestructive f_GetIteratorDestructive();
			DMibRemovesEntries CKeyIteratorReverseDestructive f_GetIteratorReverseDestructive();
			DMibRemovesEntries CKeyIteratorBidirectionalDestructive f_GetIteratorBidirectionalDestructive();
			DMibRemovesEntries CKeyIteratorBidirectionalReverseDestructive f_GetIteratorBidirectionalReverseDestructive();
		};

		struct CEntriesDestructive : public CEntries
		{
			CEntriesDestructive(TCMap &&_Map);

			DMibRemovesEntries CKeyValueIteratorDestructive f_GetIteratorDestructive();
			DMibRemovesEntries CKeyValueIteratorReverseDestructive f_GetIteratorReverseDestructive();
			DMibRemovesEntries CKeyValueIteratorBidirectionalDestructive f_GetIteratorBidirectionalDestructive();
			DMibRemovesEntries CKeyValueIteratorBidirectionalReverseDestructive f_GetIteratorBidirectionalReverseDestructive();
		};

		struct CFormatOptions
		{
			bool m_bSingleLine = false;
			bool m_bBrackets = true;
		};

	protected:
		template <typename t_CKey2, typename t_CValue2, typename t_CCompare2, typename t_CAllocator2>
		friend struct TCMap;

		template <typename t_CDestination, bool t_bIsRef>
		friend struct NPrivate::TCMapCopy;
		friend CIterator;
		friend CIteratorConst;
		friend CIteratorReverse;
		friend CIteratorReverseConst;
		friend CIteratorBidirectional;
		friend CIteratorBidirectionalConst;
		friend CIteratorBidirectionalReverse;
		friend CIteratorBidirectionalReverseConst;
		friend CMapper;
		friend CConditionalMapper;

		template <typename t_CMap2, EMapIteratorAccess t_Access2, EMapIteratorFlags t_Flags2>
		friend struct NPrivate::TCMapIterator;

		using CUserData = NTraits::TCRemoveReference<typename NPrivate::TCMapUserData<t_CKey, t_CValue>::CType>;

	public: // NOLINT(malterlib-member-order): the public declarations use the protected CUserData
		constexpr ~TCMap();
		constexpr TCMap() noexcept;

		// An allocator that can be static keeps an element inside itself, which can't be taken over: the converting forms move the elements
		TCMap(TCMap &&_Other)
			requires (!t_CAllocator::mc_CanBeStatic) = default;
		TCMap(TCMap const &_Other);
		TCMap(std::initializer_list<NStorage::TCTuple<t_CKey, t_CValue>> const &_Values);

		template <typename ...tfp_CParams>
		TCMap(CAllocatorConstructTag const &_Tag, tfp_CParams && ...p_Params);

		template <typename ...tfp_CParams>
		TCMap(CCompareConstructTag const &_Tag, tfp_CParams && ...p_Params);

		template <typename ...tfp_CAllocatorParams, typename ...tfp_CCompareParams>
		TCMap
			(
				CAllocatorConstructTag &&_AllocatorTag
				, CCompareConstructTag &&_CompareTag
				, TCConstruct<void, tfp_CAllocatorParams...> &&_ConstructAllocator
				, TCConstruct<void, tfp_CCompareParams...> &&_ConstructCompare
			)
		;

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		TCMap(TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> const &_Other);
		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		TCMap(TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> &_Other);
		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		TCMap(TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> &&_Other);

		TCMap &operator = (TCMap const &_Other);
		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		TCMap &operator = (TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> const &_Other);
		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		TCMap &operator = (TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> &_Other);
		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		TCMap &operator = (TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> &&_Other);
		TCMap &operator = (TCMap &&_Other)
			requires (!t_CAllocator::mc_CanBeStatic)
		;

		DMibRemovesEntries void f_Clear();

		// The node that holds a value: the value is a member of its node, found by the member's offset
		DMibUnverified static CNodeDestructive *fs_NodeFromData(DMibReturnsPart() DMibCastsAwayConst CUserData *_pData)
			requires (!NTraits::cIsReference<t_CValue>)
		;
		DMibUnverified static CNode const *fs_NodeFromDataConst(DMibReturnsPart() CUserData const *_pData)
			requires (!NTraits::cIsReference<t_CValue>)
		;

		static t_CKey const &fs_GetKey(DMibReturnsPart() CUserData const *_pData)
			requires (!NTraits::cIsReference<t_CValue>) //This function is not supported when mapping reference types
		;
		static t_CKey const &fs_GetKey(DMibReturnsPart() CUserData const &_Data)
			requires (!NTraits::cIsReference<t_CValue>) //This function is not supported when mapping reference types
		;

		template <typename tf_CKey, typename ...tfp_CParam>
		DMibAddsEntry DMibReturnsPart() CUserData &operator [] (tf_CKey &&_Key, tfp_CParam && ...p_Params);

		template <typename tf_CKey, typename ...tfp_CParam>
		DMibAddsEntry TCMapResult<CUserData &> operator () (tf_CKey &&_Key, tfp_CParam && ...p_Params);

		template <typename tf_CKey>
		DMibAddsEntry DMibReturnsPart() CUserData &f_Insert(tf_CKey &&_Key);
		DMibAddsEntry DMibReturnsPart() CUserData &f_Insert(CNodeHandle &&_Node);
		CUserData &f_Insert(CNodeHandle const &_Node) = delete;
		CUserData &f_Insert(CNodeHandle &_Node) = delete;

		DMibAddsEntry DMibReturnsPart() CUserData &f_InsertOrAssign(CNodeHandle &&_Node);
		CUserData &f_InsertOrAssign(CNodeHandle const &_Node) = delete;
		CUserData &f_InsertOrAssign(CNodeHandle &_Node) = delete;

		template <typename tf_FDoInsert>
		DMibAddsEntry void f_BatchMap(DMibRunsGivenFunctionInPlace tf_FDoInsert &&_fDoInsert);
		template <typename tf_FDoInsert>
		DMibAddsEntry void f_BatchMapIfNotMapped(DMibRunsGivenFunctionInPlace tf_FDoInsert &&_fDoInsert);

		template <typename tf_CKey>
		DMibReturnsPart() CUserData const &operator [] (tf_CKey &&_Key) const;

		template <typename tf_CKey>
		bool f_Exists(DMibOnlyCompared tf_CKey &&_Key) const;

		template <typename tf_CKey>
		DMibReturnsPart() CUserData const *f_FindEqual(DMibOnlyCompared tf_CKey &&_Key) const;
		template <typename tf_CKey>
		DMibGivesEntry DMibReturnsPart() CUserData *f_FindEqual(DMibOnlyCompared tf_CKey &&_Key);

		template <typename tf_CKey>
		DMibGivesEntry DMibReturnsPart() CUserData *f_FindSmallestGreaterThanEqual(DMibOnlyCompared tf_CKey &&_Key);
		template <typename tf_CKey>
		DMibReturnsPart() CUserData const *f_FindSmallestGreaterThanEqual(DMibOnlyCompared tf_CKey &&_Key) const;

		template <typename tf_CKey>
		DMibGivesEntry DMibReturnsPart() CUserData *f_FindLargestLessThanEqual(DMibOnlyCompared tf_CKey &&_Key);
		template <typename tf_CKey>
		DMibReturnsPart() CUserData const *f_FindLargestLessThanEqual(DMibOnlyCompared tf_CKey &&_Key) const;

		DMibGivesEntry DMibReturnsPart() CUserData *f_FindSmallest();
		DMibReturnsPart() CUserData const *f_FindSmallest() const;

		DMibGivesEntry DMibReturnsPart() CUserData *f_FindLargest();
		DMibReturnsPart() CUserData const *f_FindLargest() const;

		DMibGivesEntry DMibReturnsPart() CUserData *f_FindAny();
		DMibReturnsPart() CUserData const *f_FindAny() const;

		DMibGivesEntryKey DMibReturnsPart() t_CKey *f_FindSmallestKey();
		DMibReturnsPart() t_CKey const *f_FindSmallestKey() const;
		DMibGivesEntryKey DMibReturnsPart() t_CKey *f_FindLargestKey();
		DMibGivesEntryKey DMibReturnsPart() t_CKey *f_FindAnyKey();
		DMibReturnsPart() t_CKey const *f_FindLargestKey() const;

		DMibAddsEntry TCMap &operator += (TCMap const &_Other);
		DMibAddsEntry TCMap &operator += (TCMap &&_Other);
		DMibRemovesEntries TCMap &operator -= (TCMap const &_Other);

		template <typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap f_Xor(this tf_CThis &&_This, TCMap const &_Right);
		template <typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap f_Xor(this tf_CThis &&_This, TCMap &&_Right);
		template <typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap operator ^ (this tf_CThis &&_This, TCMap const &_Right);
		template <typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap operator ^ (this tf_CThis &&_This, TCMap &&_Right);

		template <typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap f_Difference(this tf_CThis &&_This, TCMap const &_Right);
		template <typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap operator - (this tf_CThis &&_This, TCMap const &_Right);

		template <EMapOperationPolicy tf_Policy, typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap f_Or(this tf_CThis &&_This, TCMap const &_Right);
		template <EMapOperationPolicy tf_Policy, typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap f_Or(this tf_CThis &&_This, TCMap &&_Right);

		template <EMapOperationPolicy tf_Policy, typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap f_And(this tf_CThis &&_This, TCMap const &_Right);
		template <EMapOperationPolicy tf_Policy, typename tf_CThis>
		DMibKeepsEntriesIf(!NTraits::cIsRValueReference<tf_CThis &&>) TCMap f_And(this tf_CThis &&_This, TCMap &&_Right);

		DMibRemovesEntries void f_Remove(DMibCastsAwayConst CUserData *_pData)
			requires (!NTraits::cIsReference<t_CValue>) //This function is not supported when mapping reference types
		;

		// This only makes sense when the actual pointer of the node is used for comparion
		DMibRemovesEntries bool f_TryRemovePointerBasedComparison(DMibCastsAwayConst CUserData *_pData)
			requires (!NTraits::cIsReference<t_CValue>) //This function is not supported when mapping reference types
		;

		template <typename tf_CKey>
		DMibRemovesEntries bool f_Remove(tf_CKey &&_Key);

		template <typename tf_CKey>
		DMibRemovesEntries CNodeHandle f_Extract(tf_CKey &&_Key);
		DMibRemovesEntries CNodeHandle f_Extract(DMibCastsAwayConst CUserData *_pData);

		template <typename tf_FOnNode>
		DMibRemovesEntries void f_ExtractAll(DMibRunsGivenFunctionInPlace tf_FOnNode &&_fOnNode);

		DMibAddsEntry void f_ExtractAndInsert(DMibRemovesEntries TCMap &_Map, DMibCastsAwayConst CUserData *_pData)
			requires (!NTraits::cIsReference<t_CValue>) //This function is not supported when mapping reference types
		;

		constexpr bool f_IsEmpty() const;
		bool f_HasOneElement() const;
		bool f_HasMoreThanOneElement() const;
		umint f_GetLen() const;
		umint f_GetDepth() const;

		DMibGivesEntry CEntries f_Entries() &;
		CEntriesConst f_Entries() const &;
		DMibRemovesEntries CEntriesDestructive f_Entries() &&;

		DMibGivesEntry CKeys f_Keys() &;
		CKeysConst f_Keys() const &;
		DMibRemovesEntries CKeysDestructive f_Keys() &&;

		CIteratorConst f_GetIterator() const;
		DMibGivesEntry CIterator f_GetIterator();
		CIteratorReverseConst f_GetIteratorReverse() const;
		DMibGivesEntry CIteratorReverse f_GetIteratorReverse();
		CIteratorBidirectionalConst f_GetIteratorBidirectional() const;
		DMibGivesEntry CIteratorBidirectional f_GetIteratorBidirectional();
		CIteratorBidirectionalReverseConst f_GetIteratorBidirectionalReverse() const;
		DMibGivesEntry CIteratorBidirectionalReverse f_GetIteratorBidirectionalReverse();

		template <typename tf_CKey>
		DMibGivesEntry CIterator f_GetIterator(tf_CKey &&_Key);
		template <typename tf_CKey>
		CIteratorConst f_GetIterator(tf_CKey &&_Key) const;
		template <typename tf_CKey>
		DMibGivesEntry CIterator f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key);
		template <typename tf_CKey>
		CIteratorConst f_GetIterator_SmallestGreaterThanEqual(tf_CKey &&_Key) const;
		template <typename tf_CKey>
		DMibGivesEntry CIterator f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key);
		template <typename tf_CKey>
		CIteratorConst f_GetIterator_LargestLessThanEqual(tf_CKey &&_Key) const;

		template <typename tf_CKey>
		DMibGivesEntry CIteratorBidirectional f_GetIteratorBidirectional(tf_CKey &&_Key);
		template <typename tf_CKey>
		CIteratorBidirectionalConst f_GetIteratorBidirectional(tf_CKey &&_Key) const;
		template <typename tf_CKey>
		DMibGivesEntry CIteratorBidirectional f_GetIteratorBidirectional_SmallestGreaterThanEqual(tf_CKey &&_Key);
		template <typename tf_CKey>
		CIteratorBidirectionalConst f_GetIteratorBidirectional_SmallestGreaterThanEqual(tf_CKey &&_Key) const;
		template <typename tf_CKey>
		DMibGivesEntry CIteratorBidirectional f_GetIteratorBidirectional_LargestLessThanEqual(tf_CKey &&_Key);
		template <typename tf_CKey>
		CIteratorBidirectionalConst f_GetIteratorBidirectional_LargestLessThanEqual(tf_CKey &&_Key) const;

		template <typename tf_CStream>
		void f_Feed(tf_CStream &_Stream) const;
		template <typename tf_CStream>
		DMibRemovesEntries void f_Consume(tf_CStream &_Stream);

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		auto operator == (TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> const &_Other) const
			noexcept(noexcept(fg_GetType<t_CKey const &>() == fg_GetType<tf_CKey const &>()) && noexcept(fg_GetType<t_CValue const &>() == fg_GetType<tf_CValue const &>()))
			-> bool
		;
		auto operator == (TCMap const &_Other) const
			noexcept(noexcept(fg_GetType<t_CKey const &>() == fg_GetType<t_CKey const &>()) && noexcept(fg_GetType<t_CValue const &>() == fg_GetType<t_CValue const &>()))
			-> bool
		;

		template <typename tf_CKey, typename tf_CValue, typename tf_CCompare, typename tf_CAllocator>
		auto operator <=> (TCMap<tf_CKey, tf_CValue, tf_CCompare, tf_CAllocator> const &_Other) const
			noexcept(noexcept(fg_GetType<t_CKey const &>() <=> fg_GetType<tf_CKey const &>()) && noexcept(fg_GetType<t_CValue const &>() <=> fg_GetType<tf_CValue const &>()))
		;
		auto operator <=> (TCMap const &_Other) const
			noexcept(noexcept(fg_GetType<t_CKey const &>() <=> fg_GetType<t_CKey const &>()) && noexcept(fg_GetType<t_CValue const &>() <=> fg_GetType<t_CValue const &>()))
		;

		template <typename tf_COption>
		bool f_FormatParseOption(CFormatOptions &_Options, tf_COption &_Option) const;
		template <typename tf_CFormatInto, typename tf_CFormatOptions>
		void f_Format(tf_CFormatInto &o_FormatInto, tf_CFormatOptions const &_Options) const;

		TCSet<t_CKey, t_CCompare, t_CAllocator> f_KeySet() const;

	protected:
		using CNodeCompare = TCConditional
			<
				NTraits::cIsSame<t_CCompare, NMib::CSort_Default>
				, NPrivate::TCMapNodeCompare_Default<CNodeDestructive, t_CKey>
				, NPrivate::TCMapNodeCompare_Custom<CNodeDestructive, t_CCompare>
			>
		;
		using CAVLTree = NIntrusive::TCAVLTree<&CMapNodeBase::m_Link, void, NMemory::CAllocator_Base, CNodeDestructive>;

		template <typename ...tfp_CAllocatorParams, typename ...tfp_CCompareParams, umint ...tfp_IndicesAllocator, umint ...tfp_IndicesCompare>
		TCMap
			(
				NMeta::TCIndices<tfp_IndicesAllocator...> const &_IndexSequenceAllocator
				, NMeta::TCIndices<tfp_IndicesCompare...> const &_IndexSequuenceCompare
				, CAllocatorConstructTag &&_AllocatorTag
				, CCompareConstructTag &&_CompareTag
				, TCConstruct<void, tfp_CAllocatorParams...> &&_ConstructAllocator
				, TCConstruct<void, tfp_CCompareParams...> &&_ConstructCompare
			)
		;

		DMibRemovesEntries CNodeHandle fp_ExtractNoRebalance(CNodeDestructive *_pParent, CNodeDestructive *_pToRemove);

		template <typename tf_CSource>
		DMibRemovesEntries inline_always void fp_CopyAll(tf_CSource &&_Other);
		template <typename tf_CSource>
		DMibRemovesEntries inline_always void fp_MoveAll(tf_CSource &&_Other);
		template <typename tf_CSource>
		DMibAddsEntry inline_always void fp_CopyAddAll(tf_CSource &&_Other);
		template <typename tf_CSource>
		DMibAddsEntry inline_always void fp_MoveAddAll(tf_CSource &&_Other);

		static constexpr bool mcp_bIsReference = NTraits::cIsReference<t_CValue>;

		DMibNoUniqueAddress t_CAllocator mp_Allocator;
		DMibNoUniqueAddress CNodeCompare mp_Compare;
		DMibOwnsLinked CAVLTree mp_Tree;
	};

	template <typename t_CType>
	concept cIsMap = NPrivate::TCIsMap<NTraits::TCRemoveReferenceAndQualifiers<t_CType>>::mc_bValue;
}

#ifndef DMibPNoShortCuts
using namespace NMib::NContainer;
#endif

#include "Map/Malterlib_Container_Map.hpp"
#include "Map/Malterlib_Container_Map_Lifetime.hpp"
#include "Map/Malterlib_Container_Map_Batch.hpp"
#include "Map/Malterlib_Container_Map_Compare.hpp"
#include "Map/Malterlib_Container_Map_Find.hpp"
#include "Map/Malterlib_Container_Map_Insert.hpp"
#include "Map/Malterlib_Container_Map_Iterator.hpp"
#include "Map/Malterlib_Container_Map_Node.hpp"
#include "Map/Malterlib_Container_Map_Remove.hpp"
#include "Map/Malterlib_Container_Map_Result.hpp"
#include "Map/Malterlib_Container_Map_Stream.hpp"
#include "Map/Malterlib_Container_Map_Operations.hpp"
#include "Map/Malterlib_Container_Map_Occupancy.hpp"
#include "Map/Malterlib_Container_Map_Extract.hpp"
#include "Map/Malterlib_Container_Map_KeyValues.hpp"
