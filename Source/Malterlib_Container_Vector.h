// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

#include <Mib/Core/Core>

#include "Malterlib_Container_Vector_Iterator.h"

namespace NMib::NContainer
{
	template <umint t_MinSize, bool t_bShrink, bool t_bCheckBounds>
	struct TCVectorOptions
	{
		static constexpr umint mc_MinSize = t_MinSize;
		static constexpr bool mc_bShrink = t_bShrink;
		static constexpr bool mc_bCheckBounds = t_bCheckBounds;
	};

	struct CVectorOptionsDefault
	{
		static constexpr umint mc_MinSize = 16;
		static constexpr bool mc_bShrink = true;
		static constexpr bool mc_bCheckBounds = true;
	};

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	struct DMibEntryContainer(t_CData) TCVector
	{
		using CData = t_CData;

		using CIterator = TCVectorIterator<t_CData>;
		using CIteratorConst = TCVectorIterator<t_CData const>;

		struct CFormatOptions
		{
			bool m_bSingleLine = false;
			bool m_bBrackets = true;
		};

		TCVector() noexcept;
		~TCVector();

		TCVector(TCVector const &_Source);
		TCVector(TCVector &_Source);
		TCVector(TCVector &&_Source);

		TCVector(std::initializer_list<t_CData> const &_Values);
		TCVector(t_CData const *_pItems, umint _nItems);
		TCVector(umint _nItems);

		template <typename ...tfp_CParams>
		TCVector(CAllocatorConstructTag const &_Tag, tfp_CParams && ...p_Params);

		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		TCVector(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Source);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		TCVector(TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Source);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		TCVector(TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Source);

		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		TCVector &operator = (TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Source);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		TCVector &operator = (TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Source);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		TCVector &operator = (TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Source);

		TCVector &operator = (TCVector const &_Source);
		TCVector &operator = (TCVector &_Source);
		TCVector &operator = (TCVector &&_Source);

		DMibGivesEntry CIterator f_GetIterator();
		DMibGivesEntry CIteratorConst f_GetIterator() const;

		DMibGivesEntry DMibReturnsPart() t_CData *f_GetArray();
		DMibGivesEntry DMibReturnsPart() t_CData const *f_GetArray() const;
		DMibRemovesEntries DMibReturnsPart() t_CData *f_GetArray(umint _Len);

		DMibGivesEntry DMibReturnsPart() t_CData &f_GetFirst();
		DMibGivesEntry DMibReturnsPart() t_CData const &f_GetFirst() const;
		DMibGivesEntry DMibReturnsPart() t_CData &f_GetLast();
		DMibGivesEntry DMibReturnsPart() t_CData const &f_GetLast() const;

		umint f_GetLen() const;
		bool f_IsEmpty() const;

		umint f_GetArrayAllocSize() const;

		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		bool operator == (TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Other) const noexcept(noexcept(fg_GetType<t_CData const &>() == fg_GetType<tf_CData const &>()));

		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		auto operator <=> (TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Other) const noexcept(noexcept(fg_GetType<t_CData const &>() <=> fg_GetType<tf_CData const &>()));

		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions, typename tf_CFunctor>
		aint f_Compare(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Other, tf_CFunctor &&_Functor) const;
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		aint f_Compare(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Other) const;
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		aint f_CompareLexicographical(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Other) const;

		template
		<
			typename tf_CData0
			, typename tf_CAllocator0
			, typename tf_COptions0
			, typename tf_CData1
			, typename tf_CAllocator1
			, typename tf_COptions1
			, typename tf_CData2
			, typename tf_CAllocator2
			, typename tf_COptions2
		>
		void f_FindDifferences
			(
				TCVector<tf_CData0, tf_CAllocator0, tf_COptions0> const &_CompareTo
				, TCVector<tf_CData1, tf_CAllocator1, tf_COptions1> *_pAdded
				, TCVector<tf_CData2, tf_CAllocator2, tf_COptions2> *_pRemoved
			)
			const
		;

		/// Insert last

		template <typename tf_CData>
		DMibRemovesEntries TCVector &operator << (tf_CData &&_Data);

		DMibRemovesEntries DMibReturnsPart() t_CData &f_Insert();
		DMibRemovesEntries DMibReturnsPart() t_CData &f_Insert(t_CData const &_Data);
		DMibRemovesEntries DMibReturnsPart() inline_small t_CData &f_Insert(t_CData &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_Insert(DMibKeepsCopyOfArgument t_CData &&_Data);

		template <typename tf_CType, typename ...tfp_CParams>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_Insert(TCConstruct<tf_CType, tfp_CParams...> &&_CreateParams);

		DMibRemovesEntries DMibReturnsPart() t_CData *f_Insert(std::initializer_list<t_CData> const &_Elements);

		DMibRemovesEntries DMibReturnsPart() t_CData *f_Insert(t_CData const *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_Insert(t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertMove(t_CData *_pData, umint _Len = 1);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_Insert(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_Insert(TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_Insert(TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);

		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertLast();
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertLast(t_CData const &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertLast(t_CData &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertLast(t_CData &&_Data);

		template <typename tf_CType, typename ...tfp_CParams>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertLast(TCConstruct<tf_CType, tfp_CParams...> &&_CreateParams);

		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertLast(t_CData const *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertLast(t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertLastMove(t_CData *_pData, umint _Len = 1);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertLast(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertLast(TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertLast(TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);

		DMibRemovesEntries t_CData *f_AddArrayAtEnd(umint _Size);

		// Insert first

		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertFirst();
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertFirst(t_CData const &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertFirst(t_CData &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertFirst(t_CData &&_Data);

		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertFirst(t_CData const *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertFirst(t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertFirstMove(t_CData *_pData, umint _Len = 1);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertFirst(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertFirst(TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertFirst(TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);

		DMibRemovesEntries t_CData &f_Push();
		DMibRemovesEntries t_CData &f_Push(t_CData const &_Data);
		DMibRemovesEntries t_CData &f_Push(t_CData &_Data);
		DMibRemovesEntries t_CData &f_Push(t_CData &&_Data);

		DMibRemovesEntries t_CData *f_Push(t_CData const *_pData, umint _Len = 1);
		DMibRemovesEntries t_CData *f_Push(t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries t_CData *f_PushMove(t_CData *_pData, umint _Len = 1);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries t_CData *f_Push(TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries t_CData *f_Push(TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries t_CData *f_Push(TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);

		// Insert before

		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(umint _Position, TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(umint _Position, TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(umint _Position, TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(umint _Position, t_CData const *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(umint _Position, t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBeforeMove(umint _Position, t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(umint _Position, t_CData const &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(umint _Position, t_CData &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(umint _Position, t_CData &&_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(umint _Position);

		template <typename tf_CIterator, typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CIterator, typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CIterator, typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData const *_pData, umint _Len = 1);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData *_pData, umint _Len = 1);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertBeforeMove(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData *_pData, umint _Len = 1);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData const &_Data);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData &_Data);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData &&_Data);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertBefore(TCVectorIterator<tf_CIterator> const &_iPosition);

		// Insert after

		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(umint _Position, TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(umint _Position, TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(umint _Position, TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(umint _Position, t_CData const *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(umint _Position, t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfterMove(umint _Position, t_CData *_pData, umint _Len = 1);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(umint _Position, t_CData const &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(umint _Position, t_CData &_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(umint _Position, t_CData &&_Data);
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(umint _Position);

		template <typename tf_CIterator, typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, TCVector<tf_CData, tf_CAllocator, tf_COptions> const &_Vector);
		template <typename tf_CIterator, typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, TCVector<tf_CData, tf_CAllocator, tf_COptions> &_Vector);
		template <typename tf_CIterator, typename tf_CData, typename tf_CAllocator, typename tf_COptions>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, TCVector<tf_CData, tf_CAllocator, tf_COptions> &&_Vector);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData const *_pData, umint _Len = 1);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData *_pData, umint _Len = 1);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData *f_InsertAfterMove(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData *_pData, umint _Len = 1);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData const &_Data);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData &_Data);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition, t_CData &&_Data);
		template <typename tf_CIterator>
		DMibRemovesEntries DMibReturnsPart() t_CData &f_InsertAfter(TCVectorIterator<tf_CIterator> const &_iPosition);

		// Other

		DMibRemovesEntries void f_Remove(umint _Start, umint _Len = 1);
		DMibRemovesEntries void f_Move(umint _FromPosition, umint _ToPosition, umint _Len = 1);

		template <typename tf_CSource>
		DMibRemovesEntries void f_Replace(tf_CSource &&_Source, umint _StartInSource = 0, umint _Len = TCLimitsInt<umint>::mc_Max, umint _StartInList = 0, umint _MinLen = 0)
			requires (NTraits::cIsSame<NTraits::TCRemoveReference<tf_CSource>, TCVector>)
		;

		DMibRemovesEntries t_CData f_Pop();
		DMibRemovesEntries t_CData f_PopBack();

		bool f_IsPosValid(aint _Index) const;
		DMibGivesEntry DMibReturnsPart() inline_small t_CData &operator [] (umint _Index);
		DMibGivesEntry DMibReturnsPart() inline_small t_CData const &operator [] (umint _Index) const;

		DMibRemovesEntries void f_Clear();
		DMibRemovesEntries void f_ClearNoTrim();

		DMibRemovesEntries void f_DeleteAll();
		DMibRemovesEntries void f_DeleteAllDefiniteType();
		template <typename tf_CAllocator2>
		DMibRemovesEntries void f_DeleteAllAllocator();
		template <typename tf_CAllocator2>
		DMibRemovesEntries void f_DeleteAllAllocatorDefiniteType();
		template <typename tf_CDeleter>
		DMibRemovesEntries void f_DeleteAllDeleter();
		DMibRemovesEntries void f_DeleteAllDeleter();

		template <typename tf_FCompare>
		DMibRemovesEntries void f_Sort(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare);
		DMibRemovesEntries void f_Sort();
		template <typename tf_FCompare>
		bool f_IsSorted(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare) const;
		bool f_IsAdjacentUnique() const;
		template <typename tf_FCompare>
		bool f_IsSortedNoDuplicates(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare) const;
		bool f_IsSortedNoDuplicates() const;

		template <typename tf_FCompare>
		DMibRemovesEntries void f_UniqueIfSorted(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare);
		DMibRemovesEntries void f_UniqueIfSorted();

		template <typename tf_CType>
		aint f_Contains(tf_CType const &_Data) const;
		template <typename tf_FUnaryPredicate>
		aint f_ContainsIf(DMibRunsGivenFunctionInPlace tf_FUnaryPredicate &&_fPredicate) const;
		template <typename tf_FCompare, typename tf_CFind>
		aint f_BinarySearch(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare, tf_CFind const &_ToFind, aint _nMax = -1) const;
		template <typename tf_CFind>
		aint f_BinarySearch(tf_CFind const &_ToFind) const;
		template <typename tf_FCompare, typename tf_CFind>
		aint f_BinarySearchLowerBound(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare, tf_CFind const &_ToFind) const;
		template <typename tf_CFind>
		aint f_BinarySearchLowerBound(tf_CFind const &_ToFind) const;
		template <typename tf_FCompare, typename tf_CFind>
		aint f_BinarySearchUpperBound(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare, tf_CFind const &_ToFind) const;
		template <typename tf_CFind>
		aint f_BinarySearchUpperBound(tf_CFind const &_ToFind) const;

		DMibRemovesEntries umint f_Grow(umint _MinLen);
		DMibRemovesEntries void f_Reserve(umint _Space);
		DMibRemovesEntries void f_SetLen(umint _Len, bool _bTrim = true);
		DMibRemovesEntries void f_SetAtLeastLen(umint _Len, umint _Grow = 4096);

		TCVector f_Reverse() const &;
		DMibRemovesEntries TCVector f_Reverse() &&;

		template <typename tf_CThis, typename tf_FTransform>
		DMibRemovesEntries auto f_Map(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FTransform &&_fTransform);

		template <typename tf_CThis, typename tf_FPredicate>
		DMibRemovesEntries auto f_Filter(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FPredicate &&_fPredicate);

		template <typename tf_FPredicate>
		bool f_Every(DMibRunsGivenFunctionInPlace tf_FPredicate &&_fPredicate) const;

		template <typename tf_FPredicate>
		bool f_Some(DMibRunsGivenFunctionInPlace tf_FPredicate &&_fPredicate) const;

		template <typename tf_CThis, typename tf_FReducer, typename tf_CAccumulator>
		DMibRemovesEntries auto f_Reduce(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer, tf_CAccumulator &&_Accumulator);

		template <typename tf_CThis, typename tf_FReducer>
		DMibRemovesEntries auto f_Reduce(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer);

		template <typename tf_CThis, typename tf_FReducer, typename tf_CAccumulator>
		DMibRemovesEntries auto f_ReduceRight(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer, tf_CAccumulator &&_Accumulator);

		template <typename tf_CThis, typename tf_FReducer>
		DMibRemovesEntries auto f_ReduceRight(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer);

		template <typename tf_COption>
		bool f_FormatParseOption(CFormatOptions &_Options, tf_COption &_Option) const;
		template <typename tf_CFormatInto, typename tf_CFormatOptions>
		void f_Format(tf_CFormatInto &o_FormatInto, tf_CFormatOptions const &_Options) const;

		template <typename tf_CContainer>
		static TCVector fs_FromContainer(tf_CContainer &&_Container);

	private:
		template <typename t_CData2, typename t_CAllocator2, typename t_COptions2>
		friend struct TCVector;

#if defined(DCompiler_MSVC_Workaround)
		static constexpr umint fsp_Alignment() // NOLINT(malterlib-header-declarations-only, malterlib-member-order): used in the alignas of CVectorData below, which needs its definition
		{
			return fg_MaxConstexpr(alignof(t_CData), alignof(umint));
		}

		class alignas(fsp_Alignment()) CVectorData
		{
		public:
			DMibUnverified DMibReturnsPart() inline_small t_CData *f_GetData();

			umint m_Length;
			umint m_AllocSize;
		};
#else
		static constexpr umint mcp_Alignment = fg_MaxConstexpr(alignof(t_CData), alignof(umint)); // NOLINT(malterlib-member-order): used in the alignas of CVectorData below

		struct alignas(mcp_Alignment) CVectorData
		{
			DMibUnverified DMibReturnsPart() inline_small t_CData *f_GetData();

			umint m_Length;
			umint m_AllocSize;
		};
#endif

		struct CStaticData : public t_CAllocator
		{
			DMibOwnedPart CVectorData *m_pData = nullptr;
		};

		DMibRemovesEntries t_CAllocator &fp_Allocator();
		DMibReturnsPart() t_CAllocator const &fp_Allocator() const;

		DMibRemovesEntries void fp_FreeData(CVectorData *_pData);
		DMibRemovesEntries CVectorData *fp_AllocData(umint _nObjects);
		DMibRemovesEntries CVectorData *fp_AllocDataGrow(umint _nObjects);

		static inline_small umint fsp_GetAllocSize(umint _NeededSize);
		static inline_small bool fsp_NeedRealloc(umint _NeededSize, CVectorData const *_pExtraData);
		static inline_small bool fsp_NeedReallocGrow(umint _NeededSize, CVectorData const *_pExtraData);
		static inline_small bool fsp_CanGrow(umint _NeededSize, CVectorData const *_pExtraData);

		template <typename tf_FCompare>
		DMibRemovesEntries void fp_InsertSort(t_CData *_pArray, aint _Low, aint _High, DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare);
		template <typename tf_FCompare>
		DMibRemovesEntries aint fp_Partition(t_CData *_pArray, aint _Low, aint _High, DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare);
		template <typename tf_FCompare>
		DMibRemovesEntries void fp_QuickSort(t_CData *_pArray, aint _Low, aint _High, DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare);

		DMibRemovesEntries DMibReturnsPart() t_CData *fp_MakeRoomBegin(umint _Len);
		DMibRemovesEntries void fp_MakeRoomBeginUndo(umint _Len);
		DMibRemovesEntries DMibReturnsPart() t_CData *fp_MakeRoomMiddle(umint _iStart, umint _Len);
		DMibRemovesEntries void fp_MakeRoomMiddleUndo(umint _iStart, umint _Len);
		DMibRemovesEntries DMibReturnsPart() t_CData *fp_MakeRoom(umint _Len);
		DMibRemovesEntries t_CData *fp_MakeNewRoom(umint _Len);

		static inline_small void fsp_CheckBounds(umint _Len, umint _Position);
		static inline_small void fsp_CheckOverlapping(umint _Start0, umint _Start1, umint _Len0, umint _Len1);

		DMibRemovesEntries void fp_Copy(TCVector const &_Source);

		template <typename tf_CIteratorData>
		umint fp_GetIteratorPos(TCVectorIterator<tf_CIteratorData> const &_iIter) const;

		DMibRemovesEntries DMibReturnsPart() inline_never t_CData &fp_Insert();
		template <typename tf_CType, typename ...tfp_CParams>
		DMibRemovesEntries DMibReturnsPart() t_CData &fp_Insert(TCConstruct<tf_CType, tfp_CParams...> &&_CreateParams);
		DMibRemovesEntries DMibReturnsPart() inline_never t_CData &fp_Insert(t_CData const &_Data);
		DMibRemovesEntries DMibReturnsPart() inline_never t_CData &fp_Insert(t_CData &&_Data);

		template <typename tf_CAllocator, typename tf_CData>
		static void fsp_DeleteAllAllocatorHelper(tf_CData *_pData);
		template <typename tf_CAllocator, typename tf_CData>
		static void fsp_DeleteAllAllocatorHelperDefiniteType(tf_CData *_pData);
		template <typename tf_CData>
		DMibRemovesEntries void fp_DeleteAllDeleterHelper(tf_CData *_pData);

		CStaticData mp_StaticData;
	};

	template <typename t_CData, typename t_CAllocator = NMib::NMemory::CAllocator_Heap, typename t_COptions = TCVectorOptions<16, false>>
	using TCGrowingVector = TCVector<t_CData, t_CAllocator, t_COptions>;

	template <typename tf_CFirst, typename ...tfp_CParams>
	auto fg_CreateVector(tf_CFirst &&_First, tfp_CParams && ...p_Params);
	template <typename tf_CReturn, typename ...tfp_CParams>
	auto fg_CreateVector(tfp_CParams && ...p_Params);

	template <typename tf_CContainer>
	auto fg_VectorFromContainer(tf_CContainer &&_Container);

	struct CSecureByteVector;

	struct CByteVector : public TCVector<uint8>
	{
		using TCVector<uint8>::TCVector;

		CByteVector(CSecureByteVector &&_Other) = delete;
		CByteVector(CSecureByteVector const &_Other) = delete;
		CByteVector(TCVector<uint8> &&_Other) = delete;
		CByteVector(TCVector<uint8> const &_Other) = delete;
		CByteVector(TCVector<uint8, NMemory::CAllocator_HeapSecure> &&_Other) = delete;
		CByteVector(TCVector<uint8, NMemory::CAllocator_HeapSecure> const &_Other) = delete;

		using TCVector<uint8>::operator =;

		CByteVector &operator = (CSecureByteVector &&_Other) = delete;
		CByteVector &operator = (CSecureByteVector const &_Other) = delete;
		CByteVector &operator = (TCVector<uint8> &&_Other) = delete;
		CByteVector &operator = (TCVector<uint8> const &_Other) = delete;
		CByteVector &operator = (TCVector<uint8, NMemory::CAllocator_HeapSecure> &&_Other) = delete;
		CByteVector &operator = (TCVector<uint8, NMemory::CAllocator_HeapSecure> const &_Other) = delete;

		CSecureByteVector f_ToSecure() const; // Accept the risk of this
		DMibReturnsPart() CByteVector const &f_ToInsecure() const &;
		CByteVector &&f_ToInsecure() &&;
		NStr::CStr f_ToString() const;
		static CByteVector fs_FromString(NStr::CStr const &_String);
		static CByteVector &&fs_AllowInsecureConversion(CByteVector &&_Other);
		static CByteVector fs_AllowInsecureConversion(CByteVector const &_Other);
		static CByteVector fs_AllowInsecureConversion(CSecureByteVector const &_Other);
	};

	struct CSecureByteVector : public TCVector<uint8, NMemory::CAllocator_HeapSecure>
	{
		using TCVector<uint8, NMemory::CAllocator_HeapSecure>::TCVector;

		CSecureByteVector(CByteVector &&_Other) = delete;
		CSecureByteVector(CByteVector const &_Other) = delete;
		CSecureByteVector(TCVector<uint8> &&_Other) = delete;
		CSecureByteVector(TCVector<uint8> const &_Other) = delete;
		CSecureByteVector(TCVector<uint8, NMemory::CAllocator_HeapSecure> &&_Other) = delete;
		CSecureByteVector(TCVector<uint8, NMemory::CAllocator_HeapSecure> const &_Other) = delete;

		using TCVector<uint8, NMemory::CAllocator_HeapSecure>::operator =;

		CSecureByteVector &operator = (CByteVector &&_Other) = delete;
		CSecureByteVector &operator = (CByteVector const &_Other) = delete;
		CSecureByteVector &operator = (TCVector<uint8> &&_Other) = delete;
		CSecureByteVector &operator = (TCVector<uint8> const &_Other) = delete;
		CSecureByteVector &operator = (TCVector<uint8, NMemory::CAllocator_HeapSecure> &&_Other) = delete;
		CSecureByteVector &operator = (TCVector<uint8, NMemory::CAllocator_HeapSecure> const &_Other) = delete;

		CByteVector f_ToInsecure() const; // Accept the risk of this
		DMibReturnsPart() CSecureByteVector const &f_ToSecure() const &;
		CSecureByteVector &&f_ToSecure() &&;
		NStr::CStrSecure f_ToString() const;
		static CSecureByteVector fs_FromString(NStr::CStrSecure const &_String);
		static CSecureByteVector &&fs_AllowInsecureConversion(CSecureByteVector &&_Other);
		static CSecureByteVector fs_AllowInsecureConversion(CSecureByteVector const &_Other);
		static CSecureByteVector fs_AllowInsecureConversion(CByteVector const &_Other);
	};

	DMibImpErrorClassDefine(CExceptionList, NException::CException);
#define DMibErrorList(d_Description) DMibImpError(NMib::NContainer::CExceptionList, d_Description)
#ifndef DMibPNoShortCuts
#	define DErrorList(d_Description) DMibErrorList(d_Description)
#endif

	DMibImpErrorClassDefine(CExceptionListBoundCheck, CExceptionList);
#define DMibErrorListBoundCheck(d_Description) DMibImpError(NMib::NContainer::CExceptionListBoundCheck, d_Description)
#define DMibErrorInstanceListBoundCheck(d_Description) DMibImpExceptionInstance(NMib::NContainer::CExceptionListBoundCheck, d_Description)
#ifndef DMibPNoShortCuts
#	define DErrorListBoundCheck(d_Description) DMibErrorListBoundCheck(d_Description)
#	define DErrorInstanceListBoundCheck(d_Description) DMibErrorInstanceListBoundCheck(d_Description)
#endif
}

#include "Vector/Malterlib_Container_Vector_Helpers.hpp"
#include "Vector/Malterlib_Container_Vector.hpp"

#include "Vector/Malterlib_Container_Vector_Allocation.hpp"
#include "Vector/Malterlib_Container_Vector_BoundsCheck.hpp"
#include "Vector/Malterlib_Container_Vector_Compare.hpp"
#include "Vector/Malterlib_Container_Vector_ConstructSetLen.hpp"
#include "Vector/Malterlib_Container_Vector_ConstructCopy.hpp"
#include "Vector/Malterlib_Container_Vector_ConstructMove.hpp"
#include "Vector/Malterlib_Container_Vector_CreateVector.hpp"
#include "Vector/Malterlib_Container_Vector_VectorFromContainer.hpp"
#include "Vector/Malterlib_Container_Vector_Delete.hpp"
#include "Vector/Malterlib_Container_Vector_Find.hpp"
#include "Vector/Malterlib_Container_Vector_Format.hpp"
#include "Vector/Malterlib_Container_Vector_Index.hpp"
#include "Vector/Malterlib_Container_Vector_InsertAfter.hpp"
#include "Vector/Malterlib_Container_Vector_InsertBefore.hpp"
#include "Vector/Malterlib_Container_Vector_InsertBeforeCopy.hpp"
#include "Vector/Malterlib_Container_Vector_InsertBeforeForwards.hpp"
#include "Vector/Malterlib_Container_Vector_InsertBeforeMove.hpp"
#include "Vector/Malterlib_Container_Vector_InsertFirst.hpp"
#include "Vector/Malterlib_Container_Vector_InsertFirstCopy.hpp"
#include "Vector/Malterlib_Container_Vector_InsertFirstForwards.hpp"
#include "Vector/Malterlib_Container_Vector_InsertFirstMove.hpp"
#include "Vector/Malterlib_Container_Vector_InsertLast.hpp"
#include "Vector/Malterlib_Container_Vector_InsertLastCopy.hpp"
#include "Vector/Malterlib_Container_Vector_InsertLastForwards.hpp"
#include "Vector/Malterlib_Container_Vector_InsertLastMove.hpp"
#include "Vector/Malterlib_Container_Vector_Iterator.hpp"
#include "Vector/Malterlib_Container_Vector_Iterator.hpp"
#include "Vector/Malterlib_Container_Vector_MakeRoom.hpp"
#include "Vector/Malterlib_Container_Vector_Move.hpp"
#include "Vector/Malterlib_Container_Vector_Remove.hpp"
#include "Vector/Malterlib_Container_Vector_Replace.hpp"
#include "Vector/Malterlib_Container_Vector_SetLen.hpp"
#include "Vector/Malterlib_Container_Vector_Sort.hpp"
#include "Vector/Malterlib_Container_Vector_Stream.hpp"
#include "Vector/Malterlib_Container_Vector_FunctionalHelpers.hpp"
#include "Vector/Malterlib_Container_Vector_Map.hpp"
#include "Vector/Malterlib_Container_Vector_Filter.hpp"
#include "Vector/Malterlib_Container_Vector_Functional.hpp"

namespace NMib::NContainer
{
	template <typename t_CType>
	concept cIsVector = NPrivate::TCIsVector<t_CType>::mc_bValue;
}

#ifndef DMibPNoShortCuts
using namespace NMib::NContainer;
#endif
