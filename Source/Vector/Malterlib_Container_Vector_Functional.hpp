// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NContainer
{
	// f_Every - Returns true if ALL elements satisfy predicate
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_FPredicate>
	bool TCVector<t_CData, t_CAllocator, t_COptions>::f_Every(DMibRunsGivenFunctionInPlace tf_FPredicate &&_fPredicate) const
	{
		if (!mp_StaticData.m_pData)
			return true;

		auto &Data = *mp_StaticData.m_pData;
		umint Len = Data.m_Length;
		t_CData const *pArray = Data.f_GetData();

		for (umint iElement = 0; iElement < Len; ++iElement)
		{
			if (!NPrivate::fg_InvokeVectorIteratorFunctor(_fPredicate, pArray[iElement], iElement, *this))
				return false;
		}
		return true;
	}

	// f_Some - Returns true if ANY element satisfies predicate
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_FPredicate>
	bool TCVector<t_CData, t_CAllocator, t_COptions>::f_Some(DMibRunsGivenFunctionInPlace tf_FPredicate &&_fPredicate) const
	{
		if (!mp_StaticData.m_pData)
			return false;

		auto &Data = *mp_StaticData.m_pData;
		umint Len = Data.m_Length;
		t_CData const *pArray = Data.f_GetData();

		for (umint iElement = 0; iElement < Len; ++iElement)
		{
			if (NPrivate::fg_InvokeVectorIteratorFunctor(_fPredicate, pArray[iElement], iElement, *this))
				return true;
		}
		return false;
	}

	// f_Reduce (with initial accumulator)
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CThis, typename tf_FReducer, typename tf_CAccumulator>
	auto TCVector<t_CData, t_CAllocator, t_COptions>::f_Reduce(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer, tf_CAccumulator &&_Accumulator)
	{
		umint Len = 0;
		NTraits::TCCopyQualifiers<NTraits::TCRemoveReference<tf_CThis>, t_CData> *pArray = nullptr;

		if (_This.mp_StaticData.m_pData)
		{
			auto &Data = *_This.mp_StaticData.m_pData;
			Len = Data.m_Length;
			pArray = Data.f_GetData();
		}

		using CAccumulator = decltype
			(
				NPrivate::fg_InvokeVectorReduceFunctor(_fReducer, fg_Forward<tf_CAccumulator>(_Accumulator), fg_ForwardAs<tf_CThis>(pArray[0]), umint(0), fg_Forward<tf_CThis>(_This))
			)
		;

		if constexpr (NTraits::cIsVoid<CAccumulator>)
		{
			for (umint iElement = 0; iElement < Len; ++iElement)
				NPrivate::fg_InvokeVectorReduceFunctor(_fReducer, fg_Forward<tf_CAccumulator>(_Accumulator), fg_ForwardAs<tf_CThis>(pArray[iElement]), iElement, fg_Forward<tf_CThis>(_This));
		}
		else
		{
			CAccumulator Accumulator = fg_Forward<tf_CAccumulator>(_Accumulator);

			for (umint iElement = 0; iElement < Len; ++iElement)
				Accumulator = NPrivate::fg_InvokeVectorReduceFunctor(_fReducer, fg_Move(Accumulator), fg_ForwardAs<tf_CThis>(pArray[iElement]), iElement, fg_Forward<tf_CThis>(_This));

			return Accumulator;
		}
	}

	// f_Reduce (without initial accumulator)
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CThis, typename tf_FReducer>
	auto TCVector<t_CData, t_CAllocator, t_COptions>::f_Reduce(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer)
	{
		umint Len = 0;
		NTraits::TCCopyQualifiers<NTraits::TCRemoveReference<tf_CThis>, t_CData> *pArray = nullptr;

		if (_This.mp_StaticData.m_pData)
		{
			auto &Data = *_This.mp_StaticData.m_pData;
			Len = Data.m_Length;
			pArray = Data.f_GetData();
		}

		using CAccumulator = typename NTraits::TCMemberFunctionPointerTraits<decltype(&NTraits::TCRemoveReference<tf_FReducer>::operator ())>::CReturn;

		CAccumulator Accumulator{};

		for (umint iElement = 0; iElement < Len; ++iElement)
			Accumulator = NPrivate::fg_InvokeVectorReduceFunctor(_fReducer, fg_Move(Accumulator), fg_ForwardAs<tf_CThis>(pArray[iElement]), iElement, fg_Forward<tf_CThis>(_This));

		return Accumulator;
	}

	// f_ReduceRight (with initial accumulator)
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CThis, typename tf_FReducer, typename tf_CAccumulator>
	auto TCVector<t_CData, t_CAllocator, t_COptions>::f_ReduceRight(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer, tf_CAccumulator &&_Accumulator)
	{
		umint Len = 0;
		NTraits::TCCopyQualifiers<NTraits::TCRemoveReference<tf_CThis>, t_CData> *pArray = nullptr;

		if (_This.mp_StaticData.m_pData)
		{
			auto &Data = *_This.mp_StaticData.m_pData;
			Len = Data.m_Length;
			pArray = Data.f_GetData();
		}

		using CAccumulator = decltype
			(
				NPrivate::fg_InvokeVectorReduceFunctor(_fReducer, fg_Forward<tf_CAccumulator>(_Accumulator), fg_ForwardAs<tf_CThis>(pArray[0]), umint(0), fg_Forward<tf_CThis>(_This))
			)
		;

		if constexpr (NTraits::cIsVoid<CAccumulator>)
		{
			for (umint iElement = Len; iElement > 0; --iElement)
			{
				NPrivate::fg_InvokeVectorReduceFunctor
					(
						_fReducer
						, fg_Forward<tf_CAccumulator>(_Accumulator)
						, fg_ForwardAs<tf_CThis>(pArray[iElement - 1])
						, iElement - 1
						, fg_Forward<tf_CThis>(_This)
					)
				;
			}
		}
		else
		{
			CAccumulator Accumulator = fg_Forward<tf_CAccumulator>(_Accumulator);

			for (umint iElement = Len; iElement > 0; --iElement)
			{
				Accumulator = NPrivate::fg_InvokeVectorReduceFunctor
					(
						_fReducer
						, fg_Move(Accumulator)
						, fg_ForwardAs<tf_CThis>(pArray[iElement - 1])
						, iElement - 1
						, fg_Forward<tf_CThis>(_This)
					)
				;
			}

			return Accumulator;
		}
	}

	// f_ReduceRight (without initial accumulator)
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CThis, typename tf_FReducer>
	auto TCVector<t_CData, t_CAllocator, t_COptions>::f_ReduceRight(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FReducer &&_fReducer)
	{
		umint Len = 0;
		NTraits::TCCopyQualifiers<NTraits::TCRemoveReference<tf_CThis>, t_CData> *pArray = nullptr;

		if (_This.mp_StaticData.m_pData)
		{
			auto &Data = *_This.mp_StaticData.m_pData;
			Len = Data.m_Length;
			pArray = Data.f_GetData();
		}

		using CAccumulator = typename NTraits::TCMemberFunctionPointerTraits<decltype(&NTraits::TCRemoveReference<tf_FReducer>::operator ())>::CReturn;

		CAccumulator Accumulator{};

		for (umint iElement = Len; iElement > 0; --iElement)
			Accumulator = NPrivate::fg_InvokeVectorReduceFunctor(_fReducer, fg_Move(Accumulator), fg_ForwardAs<tf_CThis>(pArray[iElement - 1]), iElement - 1, fg_Forward<tf_CThis>(_This));

		return Accumulator;
	}
}
