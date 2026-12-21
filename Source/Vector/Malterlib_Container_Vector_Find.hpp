// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NContainer
{
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CType>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_Contains(tf_CType const &_Data) const
	{
		aint Len = f_GetLen();
		t_CData const *pArray = f_GetArray();

		for (int iElement = 0; iElement < Len; ++iElement)
		{
			if (pArray[iElement] == _Data)
				return iElement;
		}
		return -1;
	}

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_FUnaryPredicate>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_ContainsIf(DMibRunsGivenFunctionInPlace tf_FUnaryPredicate &&_fPredicate) const
	{
		aint Len = f_GetLen();
		t_CData const *pArray = f_GetArray();

		for (int iData = 0; iData < Len; ++iData)
		{
			if (_fPredicate(pArray[iData]))
				return iData;
		}
		return -1;
	}

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_FCompare, typename tf_CFind>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_BinarySearch(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare, tf_CFind const &_ToFind, aint _nMax) const
	{
		umint Len = f_GetLen();
		if (_nMax >= 0)
			Len = fg_Min(umint(_nMax), Len);
		umint Low = 0;
		umint High = Len;
		t_CData const *pArray = f_GetArray();

		while (Low < High)
		{
			umint Mid = (Low + High) >> 1;
			if (fg_CheckOrdering(_fCompare(pArray[Mid], _ToFind)) < 0)
				Low = Mid + 1;
			else
				High = Mid;
		}
		if (Low < Len && fg_CheckOrdering(_fCompare(pArray[Low], _ToFind)) == 0)
			return Low;
		else
			return -1;
	}

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CFind>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_BinarySearch(tf_CFind const &_ToFind) const
	{
		return f_BinarySearch(CSort_Default(), _ToFind, -1);
	}

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_FCompare, typename tf_CFind>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_BinarySearchLowerBound(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare, tf_CFind const &_ToFind) const
	{
		umint Low = 0;
		umint High = f_GetLen();
		t_CData const *pArray = f_GetArray();

		if (High == 0)
			return -1;

		while (Low < High)
		{
			umint Mid = (Low + High) >> 1;
			if (fg_CheckOrdering(_fCompare(pArray[Mid], _ToFind)) < 0)
				Low = Mid + 1;
			else
				High = Mid;
		}

		return Low;
	}

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CFind>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_BinarySearchLowerBound(tf_CFind const &_ToFind) const
	{
		return f_BinarySearchLowerBound(CSort_Default(), _ToFind);
	}

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_FCompare, typename tf_CFind>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_BinarySearchUpperBound(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare, tf_CFind const &_ToFind) const
	{
		umint Low = 0;
		umint High = f_GetLen();
		t_CData const *pArray = f_GetArray();

		if (High == 0)
			return -1;

		while (Low < High)
		{
			umint Mid = (Low + High) >> 1;
			if (fg_CheckOrdering(_fCompare(pArray[Mid], _ToFind)) <= 0)
				Low = Mid + 1;
			else
				High = Mid;
		}

		return Low;
	}

	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CFind>
	aint TCVector<t_CData, t_CAllocator, t_COptions>::f_BinarySearchUpperBound(tf_CFind const &_ToFind) const
	{
		return f_BinarySearchUpperBound(CSort_Default(), _ToFind);
	}
}
